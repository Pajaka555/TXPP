/*
 * Thread.hpp
 *
 *  Created on: Jan 22, 2025
 *      Author: Pajaka
 */

#pragma once

#include "TXPP/Allocator.hpp"
#include "tx_api.h"

namespace TXPP
{
	template<typename Derived>
	class TaskBase
	{
		private:
			enum class State 			: UINT
			{
				ready 					= (0x00),
				completed 				= (0x01),
				terminated 				= (0x02),
				suspended 				= (0x03),
				sleep 					= (0x04),
				queue_suspended 		= (0x05),
				semaphore_suspended 	= (0x06),
				event_flag_suspended 	= (0x07),
				block_mem_suspended 	= (0x08),
				byte_mem_suspended 		= (0x09),
				mutex_suspended 		= (0x0D)
			};
		protected:
			struct TaskTrampoline
			{
				static void entry(ULONG arg)
				{
					auto self = static_cast<Derived*>(reinterpret_cast<void*>(arg));
					self->Run();
				}
			};

		public:
			TaskBase(size_t stack_size, const char* name, UINT priority, UINT preemption_threshold, ULONG time_slice, UINT start_cond)
			: should_run(true), handle({0}), stack_ptr(nullptr), stack_size(0)
			{
				stack_ptr = new(std::nothrow) CHAR[stack_size];

				if(stack_ptr != nullptr)
				{
					this->stack_size = stack_size;

					UINT ret;
					ret = tx_thread_create(&this->handle, const_cast<char*>(name), &TaskTrampoline::entry, reinterpret_cast<ULONG>(this)
							, this->stack_ptr, this->stack_size, priority, preemption_threshold, time_slice, start_cond);
					if(ret != TX_SUCCESS)
					{
						Error_Loop();
					}
				}
				else
				{
					Error_Loop();
				}
			}

			TaskBase(const TaskBase&) = delete;
			TaskBase(const TaskBase&&) = delete;

			virtual ~TaskBase()
			{

			}

			bool Sleep(size_t ticks)
			{
				UINT status;
				status = tx_thread_sleep(ticks);
				return status == TX_SUCCESS;
			}

			bool Terminate(void)
			{
				UINT status;
				this->should_run = false;
				status = tx_thread_terminate(&this->handle);
				return status == TX_SUCCESS;
			}

			bool Resume(void)
			{
				UINT status;
				State state;
				if(GetState(state))
				{
					if(state == State::terminated || state == State::completed)
					{
						status = Reset_Terminated();
						if(status == false)
						{
							return false;
						}
					}
				}
				this->should_run = true;
				status = tx_thread_resume(&this->handle);
				return status == TX_SUCCESS;
			}

			bool Relinquish()
			{
				tx_thread_relinquish();
				return true;
			}

			void Join()
			{
				while(true)
				{
					if(Joinable())
					{
						tx_thread_sleep(1);
					}
					else
					{
						break;
					}
				}
			}

			bool Joinable()
			{
				State state;
				if(GetState(state))
				{
					if(state != State::terminated || state != State::completed)
					{
						return true;
					}
				}
				else
				{
					//Failed to get state - should not happen
					return false;
				}

				return false;
			}

			bool GetState(State &state)
			{
				UINT status;
				UINT tmp_state = 0;
				status = tx_thread_info_get(&this->handle,nullptr,&tmp_state,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr);
				if(status == TX_SUCCESS)
				{
					state = State(tmp_state);
					return true;
				}
				return false;
			}

		protected:
			void Error_Loop()
			{
				while(true);
			}

		private:
			bool Reset_Terminated()
			{
				UINT ret;
				ret = tx_thread_reset(&this->handle);
				return ret == TX_SUCCESS;
			}

		protected:
			bool should_run;

		protected:
			TX_THREAD handle;
			CHAR* stack_ptr;
			size_t stack_size;
	};
};
