#include "MemoryPool.h"
#include <iostream>

void test_basic_allocation()
{
    std::cout << "Test 1: Basic allocation and freeing\n";
    MemoryPool* pool = create_memory_pool(sizeof(int), 5);

    int* a = (int*)allocate_block(pool);
    int* b = (int*)allocate_block(pool);
    *a = 42;
    *b = 99;

    std::cout << "Allocated values: " << *a << ", " << *b << "\n";

    free_block(pool, a);
    free_block(pool, b);
    destroy_memory_pool(pool);
}

void test_over_allocation()
{
    std::cout << "\nTest 2: Over-allocation\n";
    MemoryPool* pool = create_memory_pool(sizeof(int), 3);

    int* ptrs[4];
    for (int i = 0; i < 4; ++i)
    {
        ptrs[i] = (int*)allocate_block(pool);
        if (ptrs[i])
        {
            *ptrs[i] = i * 10;
            std::cout << "Allocated " << *ptrs[i] << "\n";
        }
        else
        {
            std::cout << "Allocation failed at index " << i << "\n";
        }
    }

    for (int i = 0; i < 3; ++i)
    {
        free_block(pool, ptrs[i]);
    }
    destroy_memory_pool(pool);
}

void test_reuse_blocks()
{
    std::cout << "\nTest 3: Reuse freed blocks\n";
    MemoryPool* pool = create_memory_pool(sizeof(int), 2);

    int* a = (int*)allocate_block(pool);
    *a = 7;
    free_block(pool, a);

    int* b = (int*)allocate_block(pool);
    *b = 21;

    std::cout << "Reused block value: " << *b << "\n";

    free_block(pool, b);
    destroy_memory_pool(pool);
}

void test_null_handling()
{
    std::cout << "\nTest 4: Null handling\n";
    free_block(nullptr, nullptr); // safe
    destroy_memory_pool(nullptr); // safe
    std::cout << "Null handling executed safely\n";
}

int main()
{
    test_basic_allocation();
    test_over_allocation();
    test_reuse_blocks();
    test_null_handling();
    return 0;
}
