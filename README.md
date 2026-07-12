# abstract-set-C

Three C implementations of the **Set** Abstract Data Type (ADT), sharing a single public interface. Developed for the *Atelier de Programmation* (PG116) at ENSEIRB-Matmeca.

## Overview

The same set API is implemented three ways, each with a different underlying data structure:

- **`sentinel/`** — fixed-size array terminated by a sentinel value
- **`dynamic/`** — heap-allocated resizable array (doubles / halves on demand)
- **`link/`** — sorted singly-linked list

All implementations are generic over the element type: a `struct set` stores `void*` elements and takes user-supplied `cmp` / `copy` / `free` callbacks at construction time, so it can hold any type.

## Public API

Defined in `set/set.h`:

```c
struct set* set__empty(int  (*dcmp)(const void*, const void*),
                       void*(*dcopy)(const void*),
                       void (*dfree)(void*));

int         set__is_empty(const struct set* se);
size_t      set__size    (const struct set* se);
int         set__find    (const struct set* se, void* c);

int         set__add     (struct set* se, void* c);   // 0 on success, <0 on failure
int         set__remove  (struct set* se, void* c);   // 0 on success, <0 on failure

struct set* set__filter  (const struct set* s, int (*filter)(void*));

void        set__print   (const struct set* se, void (*print)(void*));
void        set__free    (struct set* se);
```

Contract: on failure, `set__add` / `set__remove` leave the set unchanged. `set__free` releases the internal contents but not the `struct set*` itself (allocation policy is caller-side).

## Project layout

```
.
├── set/          # shared header + interface-level test + affectation test source
│   ├── set.h
│   ├── test_set_func.c
│   └── affectation.c
├── sentinel/     # sentinel-array implementation
├── dynamic/      # dynamic-array implementation
├── link/         # linked-list implementation + low-level `link` module
├── Makefile
├── questions.md  # course questions (French)
└── README.md
```

## Build

Requires a C99 compiler and `make`.

```sh
make build     # compile every binary
make test      # build, then run every test binary
make clean     # remove object files and binaries
make           # equivalent to `make build test`
```

Compiler flags: `-Wall -Wextra -std=c99 -g`.

## Binaries produced

Nine binaries, one per (implementation × test suite):

| Implementation | Struct-level tests | Interface tests   | Affectation tests |
| -------------- | ------------------ | ----------------- | ----------------- |
| sentinel       | `sentinel_struc`   | `sentinel_func`   | `af_sentinel`     |
| dynamic        | `dynamic_struc`    | `dynamic_func`    | `af_dynamic`      |
| link           | `link_struc`       | `link_func`       | `af_link`         |

- **`*_struc`** — implementation-specific tests, checking internal invariants (e.g. sentinel position, array capacity, list links).
- **`*_func`** — interface-level tests (`set/test_set_func.c`), using only the public API — the same source is linked against each implementation.
- **`af_*`** — assignment / aliasing tests (`set/affectation.c`), compiled three times with `-D SENTINEL`, `-D DYNAMIC`, or `-D LINK` so the same source picks up the right internal header.

## Implementation notes

**Sentinel** (`sentinel/`)
Fixed-size `void*` array of length `SET__SIZE` (default 10, override at compile time). A sentinel value `SET__BOUND` marks the end of the used region; a canary `SET__CANARY` helps catch out-of-bounds writes. Elements are kept sorted; `set__add` finds the insertion point and calls `shift_right`, `set__remove` uses `shift_left`.

**Dynamic** (`dynamic/`)
Heap-backed array with `size` and `capacity` fields. Capacity doubles when full and halves when the set drops to a quarter of it. Kept sorted, so `set__find` is O(n) linear (a binary search would fit here as a future improvement). Insert / remove reuse the same `shift_right` / `shift_left` idea but bounded by `size`.

**Link** (`link/`)
Sorted singly-linked list with an end-mark sentinel node (`LLM_SENTINEL_PTR`). The low-level `link` module exposes cell primitives (`lnk__add_head`, `lnk__add_after`, `lnk__remove_after`, `lnk__first`, …); `set_link.c` layers the set semantics on top, keeping the list sorted so `find` can stop early.

## Test suites — current status

The test bodies exist in every `test_*.c` file, but **their `main` bodies are commented out** — the tests were used interactively during development and left in-source but disabled. Running `make test` therefore executes each binary as a no-op (returns 0, prints nothing).

To run a suite, open the relevant `test_*.c`, uncomment the calls inside `main` (and the corresponding function definitions above), then rebuild:

```sh
make clean && make test
```

Each test function follows the same pattern: it prints its name, runs a series of `assert(...)` checks on the API, and prints `PASSED` at the end.

## Author

MABKHOUT Salah-Eddine

Course: ENSEIRB-Matmeca, PG116 — *Atelier de Programmation*.
