/*
 * Timer.hpp
 *
 *  Created on: Jun 10, 2024
 *      Author: Pajaka
 */

#pragma once

#include <tx_api.h>
namespace TXPP
{
	class Timer
	{
		using activation_fun_ptr = VOID (*)(ULONG);
		public:
			Timer(const char* name, activation_fun_ptr fun_ptr, ULONG expiration_input, ULONG initial_ticks, ULONG reschedule_ticks)
			//:
			{
				auto ret = tx_timer_create(&handle, (CHAR*)name, fun_ptr, expiration_input, initial_ticks, reschedule_ticks, TX_DONT_START);
				if(ret != TX_SUCCESS)
				{
					Error_Handler();
				}
			}

			bool Start(ULONG initial_ticks, ULONG reschedule_ticks)
			{
				tx_timer_change(&handle, initial_ticks, reschedule_ticks);
				tx_timer_activate(&handle);
				return true;
			}

			static void Timer_ActivationFunction(ULONG argument);

		private:
			TX_TIMER handle;
	};
}
