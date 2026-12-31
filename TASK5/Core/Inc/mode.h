#ifndef MODE_H
#define MODE_H 
#include<stdint.h>
#define MODE_SAFE 0U
#define MODE_MANUAL 1U
#define MODE_HOST 2U
extern volatile uint8_t mode;
extern volatile uint16_t manual_angle;
extern volatile uint16_t host_angle;
#endif
	
