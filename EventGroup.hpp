/*
 * EventFlagsGroup.hpp
 *
 *  Created on: Jan 22, 2025
 *      Author: Pajaka
 */

#pragma once

#include "tx_api.h"
#include "cstdint"

namespace TXPP
{
	class EventGroup
	{
		public:
			enum class Access 		: 	UINT
			{
				bit_and 			= 	2,
				bit_and_clear 		= 	3,
				bit_or 				= 	0,
				bit_or_clear 		= 	1
			};

		public:
			explicit EventGroup(const char* name)
			{
				UINT ret;
				ret = tx_event_flags_create(&this->handle,(char*)name);
				if(ret != TX_SUCCESS)
				{
					while(true)
					{

					}
				}
			}

			EventGroup(const EventGroup&) = delete;

			virtual ~EventGroup()
			{
				tx_event_flags_delete(&this->handle);
			}

			bool Get(const uint32_t flag_mask, const Access read_option, const uint32_t wait_option, uint32_t &flag)
			{
				UINT ret;
				ret = tx_event_flags_get(&this->handle, flag_mask, static_cast<UINT>(read_option), &flag, wait_option);
				return ret == TX_SUCCESS;
			}

			bool Get(const uint32_t flag_mask, const Access read_option, const uint32_t wait_option)
			{
				UINT ret;
				uint32_t flag;
				ret = tx_event_flags_get(&this->handle, flag_mask, static_cast<UINT>(read_option), &flag, wait_option);
				return ret == TX_SUCCESS;
			}

			bool Set(const uint32_t flag_mask, const Access write_option)
			{
				UINT ret;
				ret = tx_event_flags_set(&this->handle, flag_mask, static_cast<UINT>(write_option));
				return ret == TX_SUCCESS;
			}

		private:

		public:

		private:
			TX_EVENT_FLAGS_GROUP handle;
	};
};
