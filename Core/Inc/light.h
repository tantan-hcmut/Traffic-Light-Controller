/*
 * light.h
 * Traffic light control module
 * Controls 2 traffic light modules (LED1 and LED2)
 */

#ifndef INC_LIGHT_H_
#define INC_LIGHT_H_

#include "stm32f1xx_hal.h"
#include "global.h"

// Function prototypes
void light_init(void);

// Control LED 1 (Formerly NS)
void light_set_led1(LightColor color);
void light_toggle_led1(LightColor color);

// Control LED 2 (Formerly EW)
void light_set_led2(LightColor color);
void light_toggle_led2(LightColor color);

// Control Both
void light_set_both(LightColor color);
void light_toggle_both(LightColor color);
void light_off_all(void);

#endif /* INC_LIGHT_H_ */
