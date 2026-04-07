/*
 * fsm.c
 * Finite State Machine implementation
 */

#include "fsm.h"
#include "global.h"
#include "button.h"
#include "light.h"
#include "i2c-lcd.h"
#include <stdio.h>

// --- LOCAL VARIABLES ---
static uint8_t lcd_update_flag = 0;

// Temp variables for config mode
static int tempRed = 0;
static int tempYellow = 0;
static int tempGreen = 0;

/**
 * @brief Initialize FSM
 */
void fsm_init(void) {
    currentState = STATE_INIT;
    lcd_update_flag = 1;
}

/**
 * @brief Load current saved values to temp variables
 */
static void load_config_to_temp(void) {
    tempRed = redDuration;
    tempYellow = yellowDuration;
    tempGreen = greenDuration;
}

/**
 * @brief Check if saved durations are balanced
 */
static uint8_t check_saved_balance(void) {
    return (redDuration == (yellowDuration + greenDuration));
}

/**
 * @brief Update LCD display
 */
void fsm_lcd_update(void) {
    if (!lcd_update_flag) return;
    lcd_update_flag = 0;
    
    char line1[20] = {0};
    char line2[20] = {0};
    
    switch(currentState) {
        case STATE_INIT:
            sprintf(line1, "  TRAFFIC LIGHT  ");
            sprintf(line2, "  STARTING...    ");
            lcd_display_2lines(line1, line2);
            HAL_Delay(2000);
            break;
            
        case STATE_AUTO_NORM:
            // Logic hiển thị: Cố định vị trí R / Y / G
            // Biến: Đã đổi từ NS/EW sang Led1/Led2

            if (currentPhase == PHASE_1_GREEN_2_RED) {
                // Led 1 Xanh - Led 2 Đỏ
                sprintf(line1, "  R:--  Y:--  G:%02d", led1Countdown);
                sprintf(line2, "R:%02d  Y:--  G:--", led2Countdown);
            }
            else if (currentPhase == PHASE_1_YELLOW_2_RED) {
                // Led 1 Vàng - Led 2 Đỏ
                sprintf(line1, "  R:--  Y:%02d  G:--", led1Countdown);
                sprintf(line2, "R:%02d  Y:--  G:--", led2Countdown);
            }
            else if (currentPhase == PHASE_1_RED_2_GREEN) {
                // Led 1 Đỏ - Led 2 Xanh
                sprintf(line1, "  R:%02d  Y:--  G:--", led1Countdown);
                sprintf(line2, "R:--  Y:--  G:%02d", led2Countdown);
            }
            else {
                // PHASE_1_RED_2_YELLOW
                // Led 1 Đỏ - Led 2 Vàng
                sprintf(line1, "  R:%02d  Y:--  G:--", led1Countdown);
                sprintf(line2, "R:--  Y:%02d  G:--", led2Countdown);
            }
            break;
            
        case STATE_AUTO_RED:
            sprintf(line1, "  CONFIG RED     ");
            sprintf(line2, "Set:%02d  Saved:%02d", tempRed, redDuration);
            break;
            
        case STATE_AUTO_YEL:
            sprintf(line1, "  CONFIG YELLOW  ");
            sprintf(line2, "Set:%02d  Saved:%02d", tempYellow, yellowDuration);
            break;
            
        case STATE_AUTO_GRN:
            sprintf(line1, "  CONFIG GREEN   ");
            sprintf(line2, "Set:%02d  Saved:%02d", tempGreen, greenDuration);
            break;

        case STATE_AUTO_ERROR:
            sprintf(line1, "UNBALANCED MODE!");
            sprintf(line2, "R:%02d != %02d + %02d", redDuration, yellowDuration, greenDuration);
            break;

        default:
            break;
    }
    lcd_display_2lines(line1, line2);
}

/**
 * @brief Button Scan and Logic Handling
 */
void fsm_button_scan(void) {
    // BUTTON MODE: Switch States
    if (is_button_pressed(BUTTON_MODE)) {
        switch(currentState) {
            case STATE_AUTO_NORM:
                load_config_to_temp();
                currentState = STATE_AUTO_RED;
                light_off_all();
                break;

            case STATE_AUTO_RED:
                currentState = STATE_AUTO_YEL;
                break;

            case STATE_AUTO_YEL:
                currentState = STATE_AUTO_GRN;
                break;

            case STATE_AUTO_GRN:
                if (check_saved_balance()) {
                    currentState = STATE_AUTO_NORM;
                    // Reset to initial phase
                    currentPhase = PHASE_1_GREEN_2_RED;
                    led1Countdown = greenDuration;
                    led2Countdown = redDuration;
                    light_set_led1(LIGHT_GREEN);
                    light_set_led2(LIGHT_RED);
                } else {
                    currentState = STATE_AUTO_ERROR;
                    light_off_all();
                }
                break;

            case STATE_AUTO_ERROR:
                load_config_to_temp();
                currentState = STATE_AUTO_RED;
                break;

            default:
                currentState = STATE_AUTO_NORM;
                break;
        }
        lcd_update_flag = 1;
    }

    // BUTTON SAVE: Save config
    if (is_button_pressed(BUTTON_SAVE)) {
        if (currentState == STATE_AUTO_RED) {
            redDuration = tempRed;
        }
        else if (currentState == STATE_AUTO_YEL) {
            yellowDuration = tempYellow;
        }
        else if (currentState == STATE_AUTO_GRN) {
            greenDuration = tempGreen;
        }
        lcd_update_flag = 1;
    }

    // BUTTON INC: Increase Value
    if (is_button_pressed(BUTTON_INC)) {
        if (currentState == STATE_AUTO_RED) {
            tempRed = (tempRed >= 99) ? 1 : tempRed + 1;
        }
        else if (currentState == STATE_AUTO_YEL) {
            tempYellow = (tempYellow >= 99) ? 1 : tempYellow + 1;
        }
        else if (currentState == STATE_AUTO_GRN) {
            tempGreen = (tempGreen >= 99) ? 1 : tempGreen + 1;
        }
        lcd_update_flag = 1;
    }

    // BUTTON DEC: Decrease Value
    if (is_button_pressed(BUTTON_DEC)) {
        if (currentState == STATE_AUTO_RED) {
            tempRed = (tempRed <= 1) ? 99 : tempRed - 1;
        }
        else if (currentState == STATE_AUTO_YEL) {
            tempYellow = (tempYellow <= 1) ? 99 : tempYellow - 1;
        }
        else if (currentState == STATE_AUTO_GRN) {
            tempGreen = (tempGreen <= 1) ? 99 : tempGreen - 1;
        }
        lcd_update_flag = 1;
    }
}

/**
 * @brief Update countdown timer logic
 */
void fsm_countdown_update(void) {
    if (currentState != STATE_AUTO_NORM) return;

    if (led1Countdown > 0) led1Countdown--;
    if (led2Countdown > 0) led2Countdown--;

    if (led1Countdown == 0 || led2Countdown == 0) {
        switch(currentPhase) {
            case PHASE_1_GREEN_2_RED:
                // LED 1: Green -> Yellow
                currentPhase = PHASE_1_YELLOW_2_RED;
                led1Countdown = yellowDuration;
                led2Countdown = yellowDuration;
                light_set_led1(LIGHT_YELLOW);
                light_set_led2(LIGHT_RED);
                break;

            case PHASE_1_YELLOW_2_RED:
                // LED 1: Yellow -> Red, LED 2: Red -> Green
                currentPhase = PHASE_1_RED_2_GREEN;
                led1Countdown = redDuration;
                led2Countdown = greenDuration;
                light_set_led1(LIGHT_RED);
                light_set_led2(LIGHT_GREEN);
                break;

            case PHASE_1_RED_2_GREEN:
                // LED 2: Green -> Yellow
                currentPhase = PHASE_1_RED_2_YELLOW;
                led1Countdown = yellowDuration;
                led2Countdown = yellowDuration;
                light_set_led1(LIGHT_RED);
                light_set_led2(LIGHT_YELLOW);
                break;

            case PHASE_1_RED_2_YELLOW:
                // LED 2: Yellow -> Red, LED 1: Red -> Green
                currentPhase = PHASE_1_GREEN_2_RED;
                led1Countdown = greenDuration;
                led2Countdown = redDuration;
                light_set_led1(LIGHT_GREEN);
                light_set_led2(LIGHT_RED);
                break;
        }
    }
    lcd_update_flag = 1;
}

/**
 * @brief Blink LEDs in config/error modes
 */
void fsm_flash_update(void) {
    if (currentState == STATE_AUTO_RED) {
        light_toggle_both(LIGHT_RED);
    } else if (currentState == STATE_AUTO_YEL) {
        light_toggle_both(LIGHT_YELLOW);
    } else if (currentState == STATE_AUTO_GRN) {
        light_toggle_both(LIGHT_GREEN);
    } else if (currentState == STATE_AUTO_ERROR) {
        light_toggle_both(LIGHT_RED);
    }
}

/**
 * @brief Main FSM Entry
 */
void fsm_run(void) {
    if (currentState == STATE_INIT) {
        currentState = STATE_AUTO_NORM;

        // Safety check for 0 values
        if (redDuration == 0) {
            redDuration = 5; yellowDuration = 2; greenDuration = 3;
        }

        currentPhase = PHASE_1_GREEN_2_RED;
        led1Countdown = greenDuration;
        led2Countdown = redDuration;

        light_set_led1(LIGHT_GREEN);
        light_set_led2(LIGHT_RED);
        lcd_update_flag = 1;
    }
}
