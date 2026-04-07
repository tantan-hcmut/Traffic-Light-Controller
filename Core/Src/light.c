/*
 * light.c
 * Traffic light control - LED version
 * LED1: LED_RED_1, LED_YELLOW_1, LED_GREEN_1
 * LED2: LED_RED_2, LED_YELLOW_2, LED_GREEN_2
 */

#include "light.h"
#include "main.h"

/* ========= Mapping (LED 1) ========= */
#define LED1_RED_PORT    LED_RED_1_GPIO_Port
#define LED1_RED_PIN     LED_RED_1_Pin
#define LED1_YEL_PORT    LED_YELLOW_1_GPIO_Port
#define LED1_YEL_PIN     LED_YELLOW_1_Pin
#define LED1_GRN_PORT    LED_GREEN_1_GPIO_Port
#define LED1_GRN_PIN     LED_GREEN_1_Pin

/* ========= Mapping (LED 2) ========= */
#define LED2_RED_PORT    LED_RED_2_GPIO_Port
#define LED2_RED_PIN     LED_RED_2_Pin
#define LED2_YEL_PORT    LED_YELLOW_2_GPIO_Port
#define LED2_YEL_PIN     LED_YELLOW_2_Pin
#define LED2_GRN_PORT    LED_GREEN_2_GPIO_Port
#define LED2_GRN_PIN     LED_GREEN_2_Pin

#define LED_ON   GPIO_PIN_SET
#define LED_OFF  GPIO_PIN_RESET

// Toggle states
static uint8_t led1_toggle_state = 0;
static uint8_t led2_toggle_state = 0;

static void led1_all_off(void) {
    HAL_GPIO_WritePin(LED1_RED_PORT, LED1_RED_PIN, LED_OFF);
    HAL_GPIO_WritePin(LED1_YEL_PORT, LED1_YEL_PIN, LED_OFF);
    HAL_GPIO_WritePin(LED1_GRN_PORT, LED1_GRN_PIN, LED_OFF);
}

static void led2_all_off(void) {
    HAL_GPIO_WritePin(LED2_RED_PORT, LED2_RED_PIN, LED_OFF);
    HAL_GPIO_WritePin(LED2_YEL_PORT, LED2_YEL_PIN, LED_OFF);
    HAL_GPIO_WritePin(LED2_GRN_PORT, LED2_GRN_PIN, LED_OFF);
}

void light_init(void) {
    light_off_all();
    led1_toggle_state = 0;
    led2_toggle_state = 0;
}

// --- LED 1 Functions ---
void light_set_led1(LightColor color) {
    led1_all_off();
    switch (color) {
        case LIGHT_GREEN:  HAL_GPIO_WritePin(LED1_GRN_PORT, LED1_GRN_PIN, LED_ON); break;
        case LIGHT_YELLOW: HAL_GPIO_WritePin(LED1_YEL_PORT, LED1_YEL_PIN, LED_ON); break;
        case LIGHT_RED:    HAL_GPIO_WritePin(LED1_RED_PORT, LED1_RED_PIN, LED_ON); break;
        default: break;
    }
    led1_toggle_state = (color != LIGHT_OFF);
}

void light_toggle_led1(LightColor color) {
    if (led1_toggle_state) {
        light_set_led1(LIGHT_OFF);
    } else {
        light_set_led1(color);
    }
}

// --- LED 2 Functions ---
void light_set_led2(LightColor color) {
    led2_all_off();
    switch (color) {
        case LIGHT_GREEN:  HAL_GPIO_WritePin(LED2_GRN_PORT, LED2_GRN_PIN, LED_ON); break;
        case LIGHT_YELLOW: HAL_GPIO_WritePin(LED2_YEL_PORT, LED2_YEL_PIN, LED_ON); break;
        case LIGHT_RED:    HAL_GPIO_WritePin(LED2_RED_PORT, LED2_RED_PIN, LED_ON); break;
        default: break;
    }
    led2_toggle_state = (color != LIGHT_OFF);
}

void light_toggle_led2(LightColor color) {
    if (led2_toggle_state) {
        light_set_led2(LIGHT_OFF);
    } else {
        light_set_led2(color);
    }
}

// --- Both Functions ---
void light_set_both(LightColor color) {
    light_set_led1(color);
    light_set_led2(color);
}

void light_toggle_both(LightColor color) {
    if (led1_toggle_state || led2_toggle_state) {
        light_off_all();
    } else {
        light_set_both(color);
    }
}

void light_off_all(void) {
    led1_all_off();
    led2_all_off();
    led1_toggle_state = 0;
    led2_toggle_state = 0;
}
