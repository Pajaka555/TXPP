/*
 * Allocator.hpp
 *
 *  Created on: May 19, 2025
 *      Author: Pajaka
 */

#pragma once

#ifdef TX_USE_ALLOCATOR

#include "tx_api.h"
#include <cstddef>
#include <new>

extern TX_BYTE_POOL *global_allocator_pool;

static size_t allocation_count;
static size_t bytes_allocated;

void* _malloc_r(void *reent, size_t size)
{
    void* ptr = NULL;
    if (tx_byte_allocate(global_allocator_pool, &ptr, size, TX_WAIT_FOREVER) == TX_SUCCESS)
        return ptr;
    return NULL;
}

void _free_r(void *reent, void *ptr)
{
    if (ptr)
        tx_byte_release(ptr);
}

inline void* operator new(std::size_t size, const std::nothrow_t&) noexcept
{
	if(global_allocator_pool == nullptr)
		return nullptr;

    void* ptr;
    if (tx_byte_allocate(global_allocator_pool, &ptr, size, TX_NO_WAIT) != TX_SUCCESS)
    {
    	return nullptr;
    }

    allocation_count++;
    bytes_allocated += size;

    return ptr;
}

inline void* operator new[](std::size_t size, const std::nothrow_t&) noexcept
{
	if(global_allocator_pool == nullptr)
			return nullptr;

	void* ptr;
	if (tx_byte_allocate(global_allocator_pool, &ptr, size, TX_NO_WAIT) != TX_SUCCESS)
	{
		return nullptr;
	}

	allocation_count++;
	bytes_allocated += size;

	return ptr;
}

inline void operator delete(void* ptr, const std::nothrow_t&) noexcept
{
    if (ptr)
    {
        tx_byte_release(ptr);
    }
}
#endif
