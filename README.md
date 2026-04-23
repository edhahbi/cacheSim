# cacheSim

A lightweight **cache memory hierarchy simulator** written in C. It models a multi-level cache system sitting between the CPU and main memory, allowing you to observe how memory accesses propagate through the hierarchy (cache hits, cache misses, and data propagation between levels).

---

## Features

- Simulates a **multi-level cache hierarchy** with configurable cache sizes
- Models **main memory** as a byte-addressable array (size must be a power of 2)
- Tracks **valid bits** and **tags** per cache block
- Handles **cache hits and misses** with automatic data propagation:
  - On a miss: data is fetched from main memory and written into all cache levels
  - On a hit: data is propagated upward through the cache hierarchy
- Address decomposition into **block index** and **tag** fields
- Clean C API for memory hierarchy initialization and access

---

## Project Structure

```
cacheSim/
├── mem.h       # Data structures and function declarations
├── mem.c       # Core simulation logic
├── test.c      # Example usage / test driver
└── app         # Compiled binary
```

---

## Data Structures

### `cache_mem_block`
Represents a single block inside a cache:
```c
typedef struct {
    size_t  tag;        // Tag bits derived from the memory address
    bool    valid_bit;  // Whether this block holds valid data
    uint8_t data;       // The cached byte
} cache_mem_block;
```

### `cache_mem`
Represents one level of cache:
```c
typedef struct {
    cache_mem_block* blocks;  // Array of cache blocks
    size_t           c_size;  // Number of blocks in this cache
} cache_mem;
```

### `main_mem`
Represents main memory:
```c
typedef struct {
    size_t   mm_size;  // Total number of bytes
    uint8_t* blocks;   // Byte array
} main_mem;
```

### `mem_hiearchy`
The top-level structure holding all caches and main memory:
```c
typedef struct {
    cache_mem* caches;    // Array of cache levels (L1, L2, ...)
    size_t     cs_size;   // Number of cache levels
    main_mem   main_mem;  // Main memory (size must be a power of 2)
} mem_hiearchy;
```

---

## API Reference

### Initialization

| Function | Description |
|---|---|
| `init_mem_hiearchy(size_t mm_size)` | Initialize the full memory hierarchy with a given main memory size |
| `init_caches(void)` | Initialize all cache levels |
| `init_cache(cache_mem*, size_t nb_blocks)` | Initialize a single cache with a given number of blocks |
| `init_main_mem(main_mem*, size_t num_blocks)` | Initialize main memory |

### Memory Access

| Function | Description |
|---|---|
| `access_mem(size_t mem_address)` | Perform a memory access — triggers cache lookup and miss handling |

### Cache Update

| Function | Description |
|---|---|
| `update_caches_from_main(size_t mem_address)` | On a miss: fetch from main memory and populate all cache levels |
| `update_caches_from_cache(size_t c_hit, size_t src_b_index, uint8_t data)` | On a hit: propagate data upward through caches above the hit level |
| `update_block(cache_mem_block*, size_t tag, uint8_t data)` | Update a single cache block's tag and data |

### Utility / Query

| Function | Description |
|---|---|
| `get_block_index(size_t mem_address, size_t c_index)` | Compute which block index a memory address maps to in a given cache |
| `get_block_tag(size_t mem_address, size_t c_index)` | Compute the tag bits for a memory address in a given cache |
| `get_mem_data(size_t mem_address)` | Read a byte directly from main memory |
| `is_valid_tag(size_t mem_address, size_t c_index, cache_mem_block)` | Check if a block's tag matches the given address |
| `is_valid_bit(cache_mem_block)` | Check if a cache block is valid |
| `get_cache(size_t c_index)` | Get a pointer to a specific cache level |
| `get_cache_block(cache_mem*, size_t b_index)` | Get a pointer to a block within a cache |
| `get_mm()` | Get a pointer to main memory |
| `get_mm_size()` | Get the size of main memory |
| `get_cs_size()` | Get the number of cache levels |
| `bit_length(void)` | Get the number of bits needed to address main memory |

---

## Building

Compile with `gcc` (link the math library):

```bash
gcc -o cacheSim mem.c test.c -lm
```

Or run the pre-built binary:

```bash
./app
```

---

## Usage Example

The `test.c` file demonstrates basic usage:

```c
#include "mem.h"

void main() {
    // Initialize hierarchy with 256 bytes of main memory
    init_mem_hiearchy(256);

    access_mem(0);   // Miss  → fetched from main memory
    access_mem(0);   // Hit   → served from cache
    access_mem(4);   // Miss  → fetched from main memory
    access_mem(4);   // Hit   → served from cache
    access_mem(0);   // Hit or conflict miss, depending on cache size
}
```

> **Note:** Main memory size must be a power of 2 (e.g., 64, 128, 256).

---

## How It Works

1. `access_mem(addr)` searches each cache level from L1 outward.
2. If a **hit** is found at level `i`, the data is propagated upward to levels above `i` (closer to the CPU).
3. If all levels **miss**, the byte is fetched from main memory and loaded into every cache level.
4. Address decomposition uses the block count of each cache to split the address into an **index** (which block) and a **tag** (to detect conflicts).

---

## Requirements

- GCC or any C99-compatible compiler
- Standard C libraries: `stdlib.h`, `stdio.h`, `stdint.h`, `stdbool.h`, `math.h`

---

## Author

[Edhahbi Noureddine](https://github.com/edhahbi)
