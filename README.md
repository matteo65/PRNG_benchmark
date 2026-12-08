# PRNG Benchmark

A lightweight benchmark framework for measuring the computational cost of pseudo-random number generators (PRNGs).  

Unlike traditional PRNG benchmarks that measure elapsed time or throughput, this tool measures the average number of CPU cycles required to generate a single 64-bit output value.

Measurements are performed using the x86 `RDTSCP` instruction together with `LFENCE` serialization barriers, providing cycle-accurate timing with minimal operating-system interference.

This benchmark is intended to compare generators on the same machine and compiler configuration. Results obtained on different CPUs should not be considered directly comparable.

The framework can automatically build and benchmark more than 400 PRNG implementations, making it suitable for large-scale performance comparison studies under a consistent measurement methodology.

## Features

- Measures **cycles per 64-bit output**
- Uses the hardware timestamp counter (`RDTSCP`)
- Reports:
  - Minimum cycles/output
  - Median cycles/output
  - Average cycles/output
  - Maximum cycles/output
  - Coefficient of variation (CV%)
  - Quality rating (EXCELLENT, GOOD, FAIR, POOR, or INVALID)
- CPU affinity support to reduce scheduling noise
- Header-only generator interface
- Easy comparison of different PRNG implementations
- Deterministic and reproducible measurements

## Why Another PRNG Benchmark?

Most existing PRNG benchmarks focus on measuring elapsed execution time or
throughput.

This benchmark takes a different approach and directly measures CPU cycles,
allowing the cost of a generator to be evaluated independently of memory
bandwidth, operating-system timers, or wall-clock timing resolution.

The reported value answers a simple question:

> How many CPU cycles are required, on average, to produce one 64-bit random value?

## Benchmark Dataset

The benchmark framework currently includes more than 400 pseudo-random number
generator implementations.

Generator names and reference implementations were collected from the
**SmokeRand** project, one of the most comprehensive public collections of
PRNG algorithms available.

The collection covers a broad range of generator families, including:

- Linear Congruential Generators (LCG)
- Xorshift generators
- xoroshiro generators
- xoshiro generators
- Weyl-sequence generators
- SplitMix variants
- PCG variants
- SFC generators
- Hash-based generators
- Experimental and research PRNGs

The purpose of this collection is to provide a large and diverse benchmark
dataset measured under identical compiler settings and benchmark methodology.

Inclusion of a generator does not imply any recommendation regarding its
statistical quality or suitability for production use.

## Requirements

- x86-64 processor
- GCC or Clang
- Linux
- GNU extensions enabled (`-D_GNU_SOURCE`)

The benchmark relies on:

- `RDTSCP`
- `LFENCE`
- `sched_setaffinity()`

and is therefore intended primarily for modern x86-64 Linux systems.

## Quick Start

Build all included generators:

```bash
./build.sh
```

Run the complete benchmark suite:

```bash
sudo nice -n -20 ./run.sh
```

Run only generators with 64-bit state and 64-bit output:

```bash
sudo nice -n -20 ./run64.sh
```

Benchmark a single generator:

```bash
sudo nice -n -20 ./bin/sirius64 start
```

Print only the result row:

```bash
sudo nice -n -20 ./bin/sirius64 start quiet
```

Display detailed system information:

```bash
sudo nice -n -20 ./bin/sirius64 start verbose
```

## Understanding the Results

Example output:

```text
Performance measured in cycles per 64-bit output

| Generator | Min cyc/64b | Med cyc/64b | Avg cyc/64b | Max cyc/64b | C.V.%  | Quality  |
|-----------|-------------|-------------|-------------|-------------|--------|----------|
| sirius64  |       2.010 |       2.045 |       2.057 |       2.164 |   2.29 |     GOOD |
```

### Column Description

| Column | Description |
|----------|-------------|
| Min cyc/64b | Lowest measured cycles per generated 64-bit value |
| Med cyc/64b | Median cycles per generated 64-bit value |
| Avg cyc/64b | Arithmetic mean of all measurements |
| Max cyc/64b | Highest measured cycles per generated 64-bit value |
| C.V.% | Coefficient of variation expressed as a percentage |
| Quality | Stability rating derived from C.V.% |

Lower values generally indicate faster generators.

## Repository Layout

```text
├── build.sh
├── run.sh
├── run64.sh
├── README.md
├── bin/
├── report/
└── src/
    ├── prng_benchmark.c
    ├── prng_common.h
    ├── prng_template.h
    └── generators/
```

### Scripts

| Script | Description |
|----------|-------------|
| `build.sh` | Builds benchmark executables for all generators found in `src/generators/` |
| `run.sh` | Executes the complete benchmark suite |
| `run64.sh` | Executes benchmarks only for generators with 64-bit state and 64-bit output |

### Directories

| Directory | Description |
|------------|-------------|
| `src/generators/` | PRNG definitions used by the benchmark framework |
| `bin/` | Generated benchmark executables |
| `report/` | Benchmark reports and benchmark result files |

## Adding a New PRNG

Each generator is implemented as a header file placed in:

```text
src/generators/
```

A generator must provide the following interface:

```c
#define PRNG_NAME "GeneratorName"

typedef ... prng_state_t;

void prng_seed(prng_state_t *state);

uint64_t prng_next(prng_state_t *state);
```

See prng_template.h for a complete implementation example.

### Manual Build Example

The benchmark executable for a specific generator can be built manually:

```bash
gcc -I./                \
    -D_GNU_SOURCE       \
    -O3                 \
    -march=native       \
    -fno-tree-vectorize \
    -fno-unroll-loops   \
    prng_benchmark.c    \
    -include generators/prng_sirius64.h \
    -o prng_sirius64    \
    -lm
```

In normal usage, manual compilation is not required because build.sh
automatically builds all available generators.

## Measurement Quality

The benchmark automatically pins execution to a specific CPU core in order to reduce variability caused by scheduler migrations.

For best results:

- Close unnecessary applications
- Run on an otherwise idle system
- Use the performance CPU governor
- Disable unnecessary background workloads

On Linux, elevated scheduling priority is recommended:

```Shell
sudo nice -n -20 ./my_prng start
```

For maximum reproducibility:

```Shell
sudo chrt -f 99 nice -n -20 ./my_prng start
```

These settings reduce scheduler interruptions and generally lower measurement variance.

## Limitation

- x86-64 only
- Requires support for RDTSCP
- Results obtained on different microarchitectures should not be directly compared
- Measures computational cost, not application-level throughput
