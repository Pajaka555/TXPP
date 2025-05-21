/*
 * Mutex.hpp
 *
 *  Created on: 8. 6. 2023
 *      Author: Pajaka
 */

#pragma once

#include <tx_api.h>

namespace TXPP
{
	class Mutex
	{
		public:
			explicit Mutex(const char* name)
			{
				UINT ret;
				ret = tx_mutex_create(&this->handle,(char*)name,TX_INHERIT);
				if(ret != TX_SUCCESS)
				{
					while(true)
					{

					}
				}
			}

			Mutex(const Mutex&) = delete;

			virtual ~Mutex()
			{
				tx_mutex_delete(&this->handle);
			}

			bool Take(ULONG wait_time)
			{
				UINT status;
				status = tx_mutex_get(&this->handle,(ULONG)wait_time);
				return status == TX_SUCCESS;
			}

			bool Release()
			{
				UINT status;
				status = tx_mutex_put(&this->handle);
				return status == TX_SUCCESS;
			}

		private:

		public:

		private:
			TX_MUTEX handle;
	};

	class Lock_Guard final
	{
		public:
			explicit Lock_Guard(Mutex &mux)
			: mux(mux)
			{
				if(mux.Take(TX_WAIT_FOREVER) == false)
				{
					while(true)
					{

					}
				}
			}

			Lock_Guard(const Lock_Guard&) = delete;

			virtual ~Lock_Guard()
			{
				mux.Release();
			}

		private:

		public:

		private:
			Mutex &mux;
	};
}
