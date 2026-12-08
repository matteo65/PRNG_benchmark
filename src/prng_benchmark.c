/*
 * prng_benchmark.c
 *
 * Benchmark a 64-bit PRNG using direct CPU cycle measurements.
 *
 * Copyright (C) 2026 Matteo Zapparoli
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Unlike traditional throughput benchmarks that measure elapsed time,
 * this program measures the average number of CPU cycles required to
 * produce one 64-bit output. Measurements are performed using the
 * x86 RDTSCP instruction together with LFENCE serialization barriers
 * to minimize timing noise and out-of-order execution effects.
 *
 * The benchmark executes multiple independent sessions, computes 
 * min/median/average/max cycles per output, and reports the coefficient
 * of variation (CV %) to estimate measurement stability. 
 * The CV is additionally mapped to a qualitative rating
 * (EXCELLENT, GOOD, FAIR, POOR, or INVALID) to provide an 
 * immediate indication of measurement reliability.
 *
 * PRNG-specific definitions must be supplied through a header file
 * named prng.h, or by using the compiler option:
 *
 *     -include generators/prng_xxx.h
 *
 * Design goals:
 *
 *   - Measure the computational cost of the generator itself.
 *   - Minimize operating-system timing dependencies.
 *   - Provide reproducible and comparable cycle-per-output figures.
 *   - Detect unstable measurements through CV % reporting.
 *
 * This benchmark relies on GNU extensions and x86-specific intrinsics.
 * It is intended to be compiled with GCC or Clang in GNU mode.
 *
 * Recommended compiler options:
 *
 *     -D_GNU_SOURCE
 *     -O3
 *     -march=native
 *     -fno-tree-vectorize
 *     -fno-unroll-loops
 *     -lm
 *
 * Example:
 *
 *     gcc -I./                \
 *         -D_GNU_SOURCE       \
 *         -O3 -march=native   \
 *         -fno-tree-vectorize \
 *         -fno-unroll-loops   \
 *         prng_benchmark.c    \
 *         -include generators/prng_sirius64.h \
 *         -o prng_sirius64    \
 *         -lm
 *
 * Notes about measurement quality:
 *
 *   - The benchmark pins execution to a specific CPU core.
 *   - For best reproducibility, run on an otherwise idle system.
 *   - Turbo Boost, background tasks and frequency changes may
 *     increase result variability.
 *   - Running with real-time or maximum scheduling priority is
 *     recommended.
 *
 * For the most stable measurements, it is recommended to run the benchmark
 * with elevated scheduling priority:
 *
 *     sudo nice -n -20 ./prng_sirius64 start
 *
 * This reduces interference from competing user-space processes and
 * typically lowers measurement variance.
 *
 * For maximum reproducibility on Linux:
 *
 *   sudo chrt -f 99 nice -n -20 ./prng_sirius64 start
 *
 * This minimizes scheduler interruptions and is recommended when
 * publishing benchmark results.
 *
 */

#include <sched.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdarg.h>
#include <errno.h>
#include <math.h>
#include <x86intrin.h>
#include <unistd.h> // sysconf()
#include <time.h>
#include <sys/utsname.h>
#include <cpuid.h>

#define WARM_UP_SESSIONS 3
#define SESSIONS 30
#define ITERATIONS 100000000

#ifndef CPU_CORE
#define CPU_CORE 0
#endif

#define VERSION "1.0"

// Prototypes
static void copyright(void);
static inline uint64_t ticks(void);
static void fatal_error(const char *frm,...);
static void usage(char *program_name);
static uint64_t check_prng(void);
static int cmp_double(const void *a, const void *b);
static void print_datetime(void);
static void print_hostname(void);
static void print_cpu_count(void);
static void print_cpu_model(void);
static void print_os(void);
static void print_hypervisor_vendor(void);
static void print_system_info(void);

int main(int argc, char *argv[])
{
	int quiet_verbose_option = 1; // 0=quiet, 1=normal, 2=verbose
	
	long cpus = sysconf(_SC_NPROCESSORS_ONLN);

	if (CPU_CORE < cpus) {
		cpu_set_t set;
		CPU_ZERO(&set);
		CPU_SET(CPU_CORE, &set);

		if (sched_setaffinity(0, sizeof(set), &set) != 0)
			perror("Warning: sched_setaffinity failed");
	}
	else {
		fprintf(stderr,
            "Warning: CPU core %d not available, affinity disabled\n",
            CPU_CORE);
	}
	
	if(argc <= 1) {
		usage(argv[0]);
		return EXIT_SUCCESS;
	}

	if (argc < 2 || argc > 3)
		fatal_error("Invalid arguments number");

	if (strcmp(argv[1], "start") != 0)
		fatal_error("Unknown %s argument", argv[1]);

	if (argc == 3) {
		if (strcmp(argv[2], "quiet") == 0) {
			quiet_verbose_option = 0;
		}
		else if (strcmp(argv[2], "verbose") == 0) {
			quiet_verbose_option = 2;
		}
		else {
			fatal_error("Unknown %s argument", argv[2]);
		}
	}

    double results[SESSIONS];

    for (int i = -WARM_UP_SESSIONS; i < SESSIONS; i++) {

        uint64_t cycles = check_prng();

        if (i >= 0)
            results[i] = (double)cycles / ITERATIONS;
    }

    qsort(results, SESSIONS, sizeof(double), cmp_double);

    double min = results[0];
    double max = results[SESSIONS - 1];

    double med =
        (SESSIONS & 1)
            ? results[SESSIONS / 2]
            : (results[SESSIONS / 2 - 1] +
               results[SESSIONS / 2]) / 2.0;

    double sum = 0.0;

    for (size_t i = 0; i < SESSIONS; i++)
        sum += results[i];

    double avg = sum / SESSIONS;

    double sq = 0.0;

    for (size_t i = 0; i < SESSIONS; i++) {
        const double d = results[i] - avg;
        sq += d * d;
    }

    double stddev = sqrt(sq / (SESSIONS - 1));

    double cv = (avg != 0.0) ? (stddev / avg) * 100.0 : 0.0;

	char *quality;
	
	if (cv < 1.0)
		quality = "EXCELLENT";
	else if (cv < 3.0)
		quality = "GOOD";
	else if (cv < 5.0)
		quality = "FAIR";
	else if (cv < 10.0)
		quality = "POOR";
	else
		quality = "INVALID";

	if (quiet_verbose_option) {
		copyright();
		
		if(quiet_verbose_option == 2) {
			print_system_info();
		}
		
		printf("| Generator          | Min cyc/64b | Med cyc/64b | Avg cyc/64b | Max cyc/64b | C.V.%% | Quality   |\n");
		printf("|--------------------|-------------|-------------|-------------|-------------|-------|-----------|\n");
	}
	char *prng_name = PRNG_NAME;
    printf("| %-18.18s | %11.3f | %11.3f | %11.3f | %11.3f | %5.2f | %-9.9s |\n",
           prng_name, min, med, avg, max, cv, quality);

    return EXIT_SUCCESS;
}

static void copyright(void)
{
	printf("prng_benchmark v." VERSION " - Copyright(C) 2026 Matteo Zapparoli\n");
	printf("Benchmark 64-bit output PRNG: " PRNG_NAME " using direct CPU cycle measurements\n\n");
}

static void fatal_error(const char *frm,...)
{
	char message[1000];
	va_list argptr;

	va_start(argptr, frm);
	vsnprintf(message, sizeof(message), frm, argptr);
	va_end(argptr);

	if (errno) {
		fprintf(stderr, "*** Error: %s: %s\n", message, strerror(errno));
	}
	else {
		fprintf(stderr, "*** Error: %s\n", message);
	}

	exit(EXIT_FAILURE);
}

static void usage(char *program_name)
{
	copyright();
	printf("Usage: %s [start [quiet | verbose]]\n\n", program_name);
	printf("Options:\n");
	printf("   quiet   -> print only the line containing the result (no table header)\n");
	printf("   verbose -> print system info\n\n");
}

/* Read the Time Stamp Counter using RDTSCP.
 * LFENCE instructions are used to serialize execution and
 * obtain more reliable cycle measurements.
 */
static inline uint64_t ticks(void)
{
    unsigned aux;
    _mm_lfence();
    uint64_t t = __rdtscp(&aux);
    _mm_lfence();
    return t;
}

static void init_state(prng_state_t *state)
{
	uint8_t *s = (uint8_t*)state;
	uint8_t b = 1;
	for (size_t i = 0; i < sizeof(prng_state_t); i++) {
		*s++ = b++;
		if(b == 0) b = 1;
	}
}

/* Execute ITERATIONS outputs of the PRNG and return the
 * total number of elapsed CPU cycles.
 *
 * The 'sink' variable prevents the compiler from optimizing
 * away the generator calls.
 */
static uint64_t check_prng(void)
{
    prng_state_t state;
	
	init_state(&state);
	prng_seed(&state);

    uint64_t sink = 0;

    unsigned aux;

    _mm_lfence();
    uint64_t start = __rdtscp(&aux);
    _mm_lfence();

    for (size_t k = 0; k < ITERATIONS; k++)
        sink ^= prng_next(&state);

    _mm_lfence();
    uint64_t end = __rdtscp(&aux);
    _mm_lfence();

    asm volatile("" : "+r"(sink) : : "memory");

    return end - start;
}

// Comparison function for qsort
static int cmp_double(const void *a, const void *b)
{
    double da = *(const double *)a;
    double db = *(const double *)b;
    return (da > db) - (da < db);
}

void print_datetime(void)
{
    time_t now = time(NULL);
    struct tm *tm = localtime(&now);

    char buf[64];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", tm);

    printf("Date        : %s\n", buf);
}

void print_hostname(void)
{
    char hostname[256];

    if (gethostname(hostname, sizeof(hostname)) == 0)
        printf("Host        : %s\n", hostname);
}

static void print_cpu_count(void)
{
    long ncpu = sysconf(_SC_NPROCESSORS_ONLN);

    if (ncpu > 0)
        printf("CPU cores   : %ld\n", ncpu);
}

static void print_cpu_model(void)
{
    FILE *fp = fopen("/proc/cpuinfo", "r");
    if (!fp) return;

    char line[512];

    while (fgets(line, sizeof(line), fp)) {
        if (strncmp(line, "model name", 10) == 0) {
            char *p = strchr(line, ':');
            if (p) printf("CPU         : %s", p + 2);
            break;
        }
    }

    fclose(fp);
}

static void print_os(void)
{
    struct utsname u;

    if (uname(&u) == 0) {
        printf("OS          : %s %s %s\n",
               u.sysname,
               u.release,
               u.machine);
    }
}

static void print_affinity(void)
{
    cpu_set_t set;

    if (sched_getaffinity(0, sizeof(set), &set) == 0) {
        for (int i = 0; i < CPU_SETSIZE; i++) {
            if (CPU_ISSET(i, &set)) {
                printf("Affinity    : CPU %d\n", i);
                break;
            }
        }
    }
}

static void print_hypervisor_vendor(void)
{
	char vendor[13];
    unsigned int eax, ebx, ecx, edx;

    if (!__get_cpuid(1, &eax, &ebx, &ecx, &edx))
        return;

    if (!(ecx & (1u << 31)))
        return;

    __cpuid(0x40000000, eax, ebx, ecx, edx);

    memcpy(vendor + 0, &ebx, 4);
    memcpy(vendor + 4, &ecx, 4);
    memcpy(vendor + 8, &edx, 4);
    vendor[12] = '\0';
	
	printf("Environment : %s\n", vendor);
}

static void print_system_info(void)
{
    print_datetime();
    print_hostname();
    print_os();
	print_hypervisor_vendor();
    print_cpu_model();
    print_cpu_count();

    printf("Compiler    : GCC %d.%d.%d\n",
           __GNUC__,
           __GNUC_MINOR__,
           __GNUC_PATCHLEVEL__);

    print_affinity();

    putchar('\n');
}
