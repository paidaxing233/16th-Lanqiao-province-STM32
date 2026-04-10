#ifndef _INTERRUPT_H_
#define _INTERRUPT_H_

#include "main.h"

struct keys
{
	uint8_t judge_sta;
	uint8_t key_sta;
	uint16_t key_time;
	uint8_t single_flag;
	uint8_t long_flag;
};

#endif
