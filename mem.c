#include "mem.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <sys/types.h>

mem_hiearchy mem_h;

size_t bit_length(){
    return sizeof(size_t)*8;
}

size_t get_cs_size(){
    return mem_h.cs_size;
}

size_t get_mm_size(){
    return mem_h.main_mem.mm_size;
}

main_mem* get_mm(){
    return &mem_h.main_mem;
}

cache_mem* get_cache(size_t c_index){
    return &mem_h.caches[c_index];
}

cache_mem_block* get_cache_block(cache_mem* cache, size_t b_index){
    return &cache->blocks[b_index];
}

uint8_t get_mem_data(size_t mem_address){
    return mem_h.main_mem.blocks[mem_address];
}

size_t get_block_index(size_t mem_address, size_t c_index){
    size_t nb_bits = (get_cs_size() - c_index) * 2 - 1;
    size_t mask = ((size_t)1 << nb_bits) - 1;
    return mem_address & mask;
}

size_t get_block_tag(size_t mem_address, size_t c_index){
    size_t nb_bits = (get_cs_size() - c_index) * 2 - 1;
    return mem_address >> nb_bits;
}

bool is_valid_tag(size_t mem_address, size_t c_index, cache_mem_block block){
    return get_block_tag(mem_address,c_index) == block.tag;
}

bool is_valid_bit(cache_mem_block block){
    return block.valid_bit;
}

void update_block(cache_mem_block* block, size_t tag, uint8_t data){
    block->data = data;
    block->valid_bit = true;
    block->tag = tag;
}

size_t max_size(size_t mm_size){
    short n_bits = bit_length();
    short expo;
    if(n_bits == 64){
        expo = (n_bits - __builtin_clzll(mm_size) - 1);
    }else{
        expo = (n_bits - __builtin_clz(mm_size) - 1);
    }
    return floor(expo/2);
}

bool is_valid_mm_size(size_t mm_size){
    return (mm_size & (mm_size - 1)) == 0;
}

void init_main_mem(main_mem* mm ,size_t mm_size){
    mm->mm_size = mm_size;
    mm->blocks = malloc(mm_size);
}

void init_cache(cache_mem* c_mem, size_t nb_blocks){
    c_mem->c_size = nb_blocks;
    c_mem->blocks = malloc(sizeof(cache_mem_block) * nb_blocks);
    for (size_t i = 0; i < nb_blocks; i++){
        c_mem->blocks[i].tag = 0;
        c_mem->blocks[i].valid_bit = false;
        c_mem->blocks[i].data = 0;
    }
}

void init_caches(){
    mem_h.cs_size = max_size(get_mm_size());
    mem_h.caches = malloc(sizeof(cache_mem) * mem_h.cs_size);
    size_t block_size = get_mm_size() / 4;
    for (size_t c_index = 0; c_index < mem_h.cs_size; c_index++){
        init_cache(&mem_h.caches[c_index], block_size);
        block_size /= 4;
    }
}

void init_mem_hiearchy(size_t mm_size){
    if(!is_valid_mm_size(mm_size)){
        printf("the provided main memory size is not addressable");
        return;
    }
    init_main_mem(get_mm(), mm_size);
    init_caches();
}

void update_caches_from_main(size_t mem_address){
    for (size_t c_index = 0; c_index < mem_h.cs_size; c_index++){
        size_t b_index = get_block_index(mem_address, c_index);
        cache_mem_block* block = get_cache_block(get_cache(c_index), b_index);
        update_block(block, get_block_tag(mem_address, c_index), get_mem_data(mem_address));
    }
}

void update_caches_from_cache(size_t mem_address, size_t c_hit, uint8_t data){
    for(size_t c_index = 0; c_index < c_hit; c_index++){
        size_t b_index = get_block_index(mem_address, c_index);
        cache_mem_block* dest_block = get_cache_block(get_cache(c_index), b_index);
        update_block(dest_block, get_block_tag(mem_address, c_index), data);
    }
}

void access_mem(size_t mem_address){
    ssize_t c_index = mem_h.cs_size - 1;
    size_t b_index;
    cache_mem_block block;

    for (; c_index >= 0; c_index--){
        b_index = get_block_index(mem_address, c_index);
        cache_mem* cache = get_cache(c_index);

        if (b_index >= cache->c_size) return;

        block = *get_cache_block(cache, b_index);

        if(is_valid_bit(block) && is_valid_tag(mem_address, c_index, block)){
            printf("cache hit in level %zu\n", get_cs_size() - c_index);
            printf("fetching data from the cache: %d\n", block.data);
            break;
        }

        printf("cache miss in level %zu\n", get_cs_size() - c_index);
    }

    bool all_caches_miss = (c_index < 0);

    if(all_caches_miss){
        printf("fetching data from main memory: %d\n", get_mem_data(mem_address));
        update_caches_from_main(mem_address);
    }else{
        update_caches_from_cache(mem_address, c_index, block.data);
    }
}