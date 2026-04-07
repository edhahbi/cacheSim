#ifndef MEM_H
#define MEM_H

#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <math.h>

#define OUTSIDE_CACHE -1
typedef struct {
    size_t tag;
    bool valid_bit;
    uint8_t data;
} cache_mem_block;

typedef struct {
    cache_mem_block* blocks;
    size_t c_size;
} cache_mem;

typedef struct {
    size_t mm_size;
    uint8_t* blocks;
} main_mem;

typedef struct {
    cache_mem* caches;
    size_t cs_size;
    main_mem main_mem; // main memory should be addressable (2^n)
} mem_hiearchy;

extern mem_hiearchy mem_h;

// utility functions 

size_t bit_length(void);
size_t get_block_index(size_t mem_address, size_t c_index);
size_t get_block_tag(size_t mem_address, size_t c_index);
uint8_t get_mem_data(size_t mem_address);

// main memory utilities 
main_mem* get_mm();
size_t get_mm_size();


// cache utilities
size_t get_cs_size();

bool is_valid_cs_size(size_t,size_t);
bool is_valid_mm_size(size_t);

bool is_valid_tag(size_t mem_address, size_t c_index, cache_mem_block block);
bool is_valid_bit(cache_mem_block block);

cache_mem_block* get_cache_block(cache_mem* cache, size_t b_index);
cache_mem* get_cache(size_t c_index);

void update_block(cache_mem_block* block, size_t tag, uint8_t data);

// Initialization

void init_mem_hiearchy(size_t mm_size);
void init_caches(void);
void init_main_mem(main_mem* mm, size_t num_blocks);
void init_cache(cache_mem* cache, size_t nb_blocks);

//memory access 
void access_mem(size_t mem_address);

//cache update 

void update_caches_from_main(size_t mem_address);
void update_caches_from_cache(size_t c_hit, size_t src_b_index ,uint8_t src_b_data);

#endif 