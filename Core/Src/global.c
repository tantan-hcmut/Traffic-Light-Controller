/*
 * global.c
 * Global variables implementation
 */

#include "global.h"

// Global state variables
SystemState currentState = STATE_INIT;
TrafficPhase currentPhase = PHASE_1_GREEN_2_RED;

// Default durations
uint8_t redDuration = 5;
uint8_t yellowDuration = 2;
uint8_t greenDuration = 3;

// Countdowns (Renamed)
uint8_t led1Countdown = 0;
uint8_t led2Countdown = 0;

// Balance check flag
uint8_t isBalanced = 1;

/**
 * @brief Initialize global variables
 */
void global_init(void) {
    currentState = STATE_INIT;
    currentPhase = PHASE_1_GREEN_2_RED;
    
    // Default balanced times
    redDuration = 5;
    yellowDuration = 2;
    greenDuration = 3;
    
    led1Countdown = 0;
    led2Countdown = 0;
    isBalanced = 1;
}
