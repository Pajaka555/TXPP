/*
 * Queue.hpp
 *
 *  Created on: Jan 22, 2025
 *      Author: Pajaka
 */

#pragma once

#include <tx_api.h>
#include "TXPP/Allocator.hpp"

namespace TXPP
{
	class Queue
	{
		public:
			Queue(TX_BYTE_POOL *bp, const char* name, size_t element_size, size_t number_of_elements)
			: element_size(element_size), max_elements(number_of_elements)
			{
				UINT ret;

				UINT message_size = (element_size >> 2) + ((UINT)(element_size % 4) > 0);		//element size / 4 + (element size % 4 > 0)
				queue_size = number_of_elements * (message_size * sizeof(uint32_t));

				uint8_t *queue_buffer;
				if(tx_byte_allocate(bp,(void**)&queue_buffer,queue_size,TX_NO_WAIT) != TX_SUCCESS)
				{
					while(true)
					{

					}
				}

				//uint8_t *queue_buffer = new(bp) uint8_t[queue_size];
				ret = tx_queue_create(&this->handle,(char*)name, message_size, queue_buffer, queue_size);

				if(ret != TX_SUCCESS)
				{
					while(true)
					{

					}
				}
			}

			Queue(const char* name, const size_t element_size, const size_t number_of_elements)
			: element_size{element_size}, max_elements{number_of_elements}
			{
				UINT ret;
				const UINT message_size = (element_size >> 2) + ((UINT)(element_size % 4) > 0);		//element size / 4 + (element size % 4 > 0)
				queue_size = number_of_elements * (message_size * sizeof(uint32_t));

				uint8_t *queue_buffer = new(std::nothrow) uint8_t[queue_size];
				if(queue_buffer == nullptr)
				{
					while(true)
					{

					}
				}

				ret = tx_queue_create(&this->handle,(char*)name, message_size, queue_buffer, queue_size);
				if(ret != TX_SUCCESS)
				{
					while(true)
					{

					}
				}
			}


			Queue(const Queue&) = delete;

			bool Push(const void* const source_ptr,ULONG wait_option)
			{
				UINT ret;
				ret = tx_queue_send(&this->handle,const_cast<void*>(source_ptr),wait_option);
				return  ret == TX_SUCCESS;
			}

			bool Get(const void* const destination_ptr, ULONG wait_option)
			{
				UINT ret;
				ret = tx_queue_receive(&this->handle,const_cast<void*>(destination_ptr),wait_option);
				return ret == TX_SUCCESS;
			}

			bool Flush(void)
			{
				UINT ret;
				ret = tx_queue_flush(&this->handle);
				return ret == TX_SUCCESS;
			}

			bool Empty()
			{
				UINT ret;
				uint32_t enqueued = 0;
				ret = tx_queue_info_get(&this->handle, NULL, &enqueued,NULL,NULL,NULL,NULL);
				return enqueued == 0 && ret == TX_SUCCESS;
			}

			virtual ~Queue()
			{
				tx_queue_delete(&this->handle);
			}
		private:

		public:

		private:
			TX_QUEUE handle;
			size_t element_size;
			size_t max_elements;
			size_t queue_size;
	};
};
