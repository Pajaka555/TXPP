/*
 * Allocator.hpp
 *
 *  Created on: May 19, 2025
 *      Author: Pajaka
 */

#pragma once

#include "new"
#include "tx_api.h"
#include "cstddef"
#include "cstdint"

extern TX_BYTE_POOL *allocator_pool;

inline void *_sbrk(ptrdiff_t incr)
{
	return nullptr;
}

inline void* operator new(std::size_t size, const std::nothrow_t&) noexcept
{
	if(allocator_pool == nullptr)
		return nullptr;

    void* ptr;
    if (tx_byte_allocate(allocator_pool, &ptr, size, TX_NO_WAIT) != TX_SUCCESS)
    {
    	return nullptr;
    }

    return ptr;
}

inline void* operator new(std::size_t size, const std::nothrow_t&, TX_BYTE_POOL *pool) noexcept
{
	if(pool == nullptr)
		return nullptr;

    void* ptr;
    if (tx_byte_allocate(pool, &ptr, size, TX_NO_WAIT) != TX_SUCCESS)
    {
    	return nullptr;
    }

    return ptr;
}

inline void* operator new[](std::size_t size, const std::nothrow_t&) noexcept
{
	if(allocator_pool == nullptr)
			return nullptr;

	void* ptr;
	if (tx_byte_allocate(allocator_pool, &ptr, size, TX_NO_WAIT) != TX_SUCCESS)
	{
		return nullptr;
	}
	return ptr;
}

inline void* operator new[](std::size_t size, const std::nothrow_t&, TX_BYTE_POOL *pool) noexcept
{
	if(pool == nullptr)
			return nullptr;

	void* ptr;
	if (tx_byte_allocate(pool, &ptr, size, TX_NO_WAIT) != TX_SUCCESS)
	{
		return nullptr;
	}
	return ptr;
}

inline void operator delete(void* ptr, const std::nothrow_t&) noexcept
{
    if (ptr)
    {
        tx_byte_release(ptr);
    }
}

inline uint8_t* Allocate(TX_BYTE_POOL &byte_pool, size_t size)
{
	uint8_t *ptr;
	UINT ret;

	ret = tx_byte_allocate(&byte_pool, (void**) &ptr, size, TX_WAIT_FOREVER);
	if (ret == TX_SUCCESS)
	{
		return ptr;
	}
	else
	{
		return nullptr;
	}
}

class Allocator
{
	private:
		explicit Allocator(TX_BYTE_POOL *byte_pool)
		: main_pool{byte_pool}
		{

		};
	public:

		static Allocator& Create(TX_BYTE_POOL *byte_pool)
		{
			static Allocator allocator(byte_pool);
			Allocator::instance = &allocator;
			allocator_pool = byte_pool;
			return allocator;
		}

		static Allocator& Get()
		{
			return *Allocator::instance;
		}

		bool Allocate(size_t bytes, uint8_t *memory_ptr)
		{
			//allocator_pool = main_pool;
			memory_ptr = new(std::nothrow, main_pool) uint8_t[bytes];
			return memory_ptr != nullptr;
		}

		TX_BYTE_POOL* GetPool()
		{
			return main_pool;
		}

	private:
		static inline Allocator* instance = nullptr;
		TX_BYTE_POOL *main_pool;
};
