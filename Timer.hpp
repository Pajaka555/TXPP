/*
 * Timer.hpp
 *
 *  Created on: Jun 10, 2024
 *      Author: Pajaka
 */

#pragma once

#include <tx_api.h>

#include "functional"

namespace TXPP
{
	class Timer
	{
		public:
			Timer(const char* name)
			: handle{0}, callback{nullptr}
			{
				auto ret = tx_timer_create(&handle, const_cast<char*>(name), &Timer::Trampoline, reinterpret_cast<ULONG>(this), 1, 0, TX_DONT_START);
				if(ret != TX_SUCCESS)
				{
					while(true)
					{

					}
				}
			}

			Timer(const Timer&) = delete;
			Timer& operator=(const Timer&) = delete;

			~Timer()
			{
				tx_timer_deactivate(&handle);
				tx_timer_delete(&handle);
				destroy_callable();
			}

			template <typename Callable>
			void Start(Callable&& callable, ULONG ticks, ULONG reschedule_ticks)
			{
				assign_callable(std::forward<Callable>(callable));
				tx_timer_change(&handle, ticks, reschedule_ticks);
				tx_timer_activate(&handle);
			}

			void Stop()
			{
				/* No need to delete callback, it will be deleted and recreated during subsequent Start - just deactivate*/
				tx_timer_deactivate(&handle);
			}

			bool Running()
			{
				/*Get the timer status*/
				char *name;
				UINT active;
				ULONG remaining_ticks, reschedule_ticks;
				TX_TIMER *next_timer;

				tx_timer_info_get(&handle,&name,&active,&remaining_ticks,&reschedule_ticks,&next_timer);

				/*Return the active flag equals TRUE - ie timer running*/
				return active == TX_TRUE;
			}


		protected:
			/*Trampoline function - wraps the C-style callback signature*/
			static void Trampoline(ULONG arg)
			{
				auto self = reinterpret_cast<Timer*>(arg);
				if (self->callback)
				{
					/*Call the actual registered callback*/
					self->callback->invoke(self->callback);
				}
			}

			/*Helper to avoid problems with CRTP template implementation not known during compilation*/
			struct CallableHolderBase
			{
				/*Simple C-style function pointer - same signature as the required trampoline*/
				void (*invoke)(void*);
			};

			template <typename Callable>
			struct CallableHolder : CallableHolderBase
			{
				Callable callable;

				explicit CallableHolder(Callable&& c)
					: callable(std::forward<Callable>(c))
				{
					/*Actual callback registration - just a function pointer*/
					this->invoke = &CallableHolder::call;
				}

				/*C-style callback function*/
				static void call(void* self)
				{
					auto* derived = static_cast<CallableHolder*>(self);
					derived->callable();
				}
			};

			template <typename Callable>
			void assign_callable(Callable&& callable)
			{
				static_assert(sizeof(CallableHolder<Callable>) <= sizeof(storage),
							  "Timer callable too large for inline storage");

				/*Clear the old one*/
				destroy_callable();
				/*Placement new - no actual allocation is taking place - ensures proper construction and destruction behavior*/
				/*Storage is static allocated */
				callback = new (storage) CallableHolder<Callable>(std::forward<Callable>(callable));
			}

			void destroy_callable()
			{
				if (callback)
				{
					/*"Placement" destroy*/
					std::destroy_at(callback);
					callback = nullptr;
				}
			}

		protected:
			TX_TIMER handle;

			static constexpr size_t storage_size = 64;
			__attribute__((aligned(32))) unsigned char storage[storage_size];

			CallableHolderBase* callback;
	};

	class OneShotTimer : public Timer
	{
		public:
			OneShotTimer(const char* name)
			: Timer(name)
			{

			}

			template <typename Callable>
			void Start(Callable&&, ULONG, ULONG) = delete;	/* Prevent using the periodic timer start */

			template <typename Callable>
			void Start(Callable&& callable, ULONG ticks)
			{
				assign_callable(std::forward<Callable>(callable));
				tx_timer_change(&handle, ticks, 0);
				tx_timer_activate(&handle);
			}
	};
}
