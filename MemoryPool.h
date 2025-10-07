#ifndef MEMORY_POOL_H
#define MEMORY_POOL_H

#include <cstddef>
#include <cstdlib>

struct MemoryBlock
{
    MemoryBlock* next;
};

struct MemoryPool
{
    size_t block_size;
    size_t block_count;
    MemoryBlock* free_blocks;
};

// Create a memory pool
inline MemoryPool* create_memory_pool(size_t block_size, size_t block_count)
{
    MemoryPool* pool = (MemoryPool*)std::malloc(sizeof(MemoryPool));
    if (!pool)
    {
        return nullptr;
    }

    pool->block_size = block_size;
    pool->block_count = block_count;
    pool->free_blocks = nullptr;

    size_t actual_block_size = sizeof(MemoryBlock) + block_size;

    MemoryBlock* blocks = (MemoryBlock*)std::malloc(actual_block_size * block_count);
    if (!blocks)
    {
        std::free(pool);
        return nullptr;
    }

    for (size_t i = 0; i < block_count; ++i)
    {
        MemoryBlock* block = (MemoryBlock*)((char*)blocks + i * actual_block_size);
        block->next = pool->free_blocks;
        pool->free_blocks = block;
    }

    return pool;
}

// Allocate a block from pool
inline void* allocate_block(MemoryPool* pool)
{
    if (!pool || !pool->free_blocks)
    {
        return nullptr;
    }

    MemoryBlock* block = pool->free_blocks;
    pool->free_blocks = block->next;

    return (void*)((char*)block + sizeof(MemoryBlock));
}

// Free a block back to pool
inline void free_block(MemoryPool* pool, void* block)
{
    if (!pool || !block)
    {
        return;
    }

    MemoryBlock* mem_block = (MemoryBlock*)((char*)block - sizeof(MemoryBlock));
    mem_block->next = pool->free_blocks;
    pool->free_blocks = mem_block;
}

// Helper to find original allocation
inline MemoryBlock* find_original_allocation(MemoryPool* pool)
{
    if (!pool || !pool->free_blocks)
    {
        return nullptr;
    }

    MemoryBlock* current = pool->free_blocks;
    MemoryBlock* lowest = current;

    while (current)
    {
        if (current < lowest)
        {
            lowest = current;
        }
        current = current->next;
    }

    return lowest;
}

// Destroy memory pool
inline void destroy_memory_pool(MemoryPool* pool)
{
    if (pool)
    {
        MemoryBlock* original = find_original_allocation(pool);
        if (original)
        {
            std::free(original);
        }
        std::free(pool);
    }
}

#endif // MEMORY_POOL_H
