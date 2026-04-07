/*
 * button.h
 * Button handling with debouncing
 */

#ifndef INC_BUTTON_H_
#define INC_BUTTON_H_

#include "stm32f1xx_hal.h"

#define NUM_BUTTONS    4

// Button states
#define BUTTON_RELEASED  0
#define BUTTON_PRESSED   1

#define DEBOUNCE_TIME    5  // 5 * 10ms = 50ms

// Button press flags (read only)
extern uint8_t button_flag[NUM_BUTTONS];

// Function prototypes
void button_init(void);
void button_reading(void);
uint8_t is_button_pressed(uint8_t index);
uint8_t is_button_long_pressed(uint8_t index);

#endif /* INC_BUTTON_H_ */
