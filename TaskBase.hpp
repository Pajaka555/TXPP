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
		public:
			TaskBase(TX_BYTE_POOL *byte_pool, size_t stack_size, char* const name, ULONG argument, UINT priority,
					UINT preemption_threshold, ULONG time_slice, UINT start_cond)
			: task_argument({0}),should_run(true), handle({0}), stack_ptr(nullptr), stack_size(0)
			{
				if(tx_byte_allocate(byte_pool,(void**)&this->stack_ptr,stack_size,TX_NO_WAIT) != TX_SUCCESS)
				{
					Error_Loop();
				}
				else
				{
					this->stack_size = stack_size;
				}

				task_argument.taskArgument = argument;
				task_argument.taskPointer = reinterpret_cast<ULONG>(this);

				UINT ret;
				ret = tx_thread_create(&this->handle, name, TaskBase::taskfunction, reinterpret_cast<ULONG>(&this->task_argument)
						, this->stack_ptr, this->stack_size, priority, preemption_threshold, time_slice, start_cond);
				if(ret != TX_SUCCESS)
				{
					Error_Loop();
				}
			}

			TaskBase(size_t stack_size, char* const name, ULONG argument, UINT priority, UINT preemption_threshold, ULONG time_slice, UINT start_cond)
			: task_argument({0}),should_run(true), handle({0}), stack_ptr(nullptr), stack_size(0)
			{
				stack_ptr = new(std::nothrow) CHAR[stack_size];
				if(stack_ptr != nullptr)
				{
					this->stack_size = stack_size;
					task_argument.taskArgument = argument;
					task_argument.taskPointer = reinterpret_cast<ULONG>(this);

					UINT ret;
					ret = tx_thread_create(&this->handle, name, TaskBase::taskfunction, reinterpret_cast<ULONG>(&this->task_argument)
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
			virtual void task(ULONG argument) = 0;

			static void taskfunction(ULONG argument)
			{
				TaskArgument* arg = (TaskArgument*) argument;
				TaskBase *task = (TaskBase*)(arg->taskPointer);
				task->task(arg->taskArgument);
			}

		private:
			bool Reset_Terminated()
			{
				UINT ret;
				ret = tx_thread_reset(&this->handle);
				return ret == TX_SUCCESS;
			}

			void Error_Loop()
			{
				while(true);
			}

		private:
			struct TaskArgument
			{
				ULONG taskPointer;		//Address of "this"
				ULONG taskArgument; 	//Task argument - can be a pointer again
			} task_argument;

		public:

		protected:
			bool should_run;

		protected:
			TX_THREAD handle;
			CHAR* stack_ptr;
			size_t stack_size;
	};
};
