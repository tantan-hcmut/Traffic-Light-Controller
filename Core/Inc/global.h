/*
 * global.h
 * Global definitions, constants, and variables for traffic light system
 */

#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include "stm32f1xx_hal.h"

// FSM States
typedef enum {
    STATE_INIT,       // Initialization state
    STATE_AUTO_NORM,  // Auto operation with normal mode
    STATE_AUTO_RED,   // Auto config RED mode
    STATE_AUTO_YEL,   // Auto config YELLOW mode
    STATE_AUTO_GRN,   // Auto config GREEN mode
    STATE_AUTO_ERROR  // Error state (unbalanced duration)
} SystemState;

// Traffic light colors
typedef enum {
    LIGHT_OFF = 0b00,
    LIGHT_GREEN = 0b01,
    LIGHT_YELLOW = 0b10,
    LIGHT_RED = 0b11
} LightColor;

// Traffic Phases (Updated NS -> 1, EW -> 2)
typedef enum {
    PHASE_1_GREEN_2_RED,   // LED 1: Green,  LED 2: Red
    PHASE_1_YELLOW_2_RED,  // LED 1: Yellow, LED 2: Red
    PHASE_1_RED_2_GREEN,   // LED 1: Red,    LED 2: Green
    PHASE_1_RED_2_YELLOW   // LED 1: Red,    LED 2: Yellow
} TrafficPhase;

// Button Mapping (Indices)
#define BUTTON_DEC   0   // Nút 1: Giảm
#define BUTTON_INC   1   // Nút 2: Tăng
#define BUTTON_MODE  2   // Nút 3: Chuyển chế độ
#define BUTTON_SAVE  3   // Nút 4: Lưu

// Global state variables
extern SystemState currentState;
extern TrafficPhase currentPhase;

// Countdown times (in seconds)
extern uint8_t redDuration;
extern uint8_t yellowDuration;
extern uint8_t greenDuration;

// Current countdown timers (Updated Names)
extern uint8_t led1Countdown;
extern uint8_t led2Countdown;

// Balance check flag
extern uint8_t isBalanced;

// Function prototypes
void global_init(void);

#endif /* INC_GLOBAL_H_ */
