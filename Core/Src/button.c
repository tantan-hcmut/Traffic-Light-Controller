/*
 * button.c
 * Button handling implementation with debouncing
 * Supports 4 buttons: DEC, INC, MODE, SAVE
 */
/*
 * button.c
 * Updated pin mapping based on user request:
 * Button 1 (PA0), Button 2 (PA1), Button 3 (PA4), Button 4 (PB0)
 */

#include "button.h"
#include "main.h"

// --- CẤU HÌNH LOGIC ---
// Biến trạng thái nút
static uint8_t button_current[NUM_BUTTONS] = {BUTTON_RELEASED};
static uint8_t button_last[NUM_BUTTONS] = {BUTTON_RELEASED};
static uint8_t button_stable[NUM_BUTTONS] = {BUTTON_RELEASED};
static uint8_t button_debounce_counter[NUM_BUTTONS] = {0};

// Cờ báo nhấn nút (Flag) - Không dùng static để extern được
uint8_t button_flag[NUM_BUTTONS] = {0};

// Xử lý nhấn giữ (Long press)
static uint16_t button_long_press_counter[NUM_BUTTONS] = {0};
static uint8_t button_long_press_flag[NUM_BUTTONS] = {0};

/**
 * @brief Khởi tạo button
 */
void button_init(void) {
    for (uint8_t i = 0; i < NUM_BUTTONS; i++) {
        button_current[i] = BUTTON_RELEASED;
        button_last[i] = BUTTON_RELEASED;
        button_stable[i] = BUTTON_RELEASED;
        button_debounce_counter[i] = 0;
        button_flag[i] = 0;
        button_long_press_counter[i] = 0;
        button_long_press_flag[i] = 0;
    }
}

/**
 * @brief Đọc trạng thái vật lý từ GPIO
 * @param index: Số thứ tự nút (0 đến 3)
 */
static uint8_t read_button_gpio(uint8_t index) {
    GPIO_PinState state = GPIO_PIN_SET; // Mặc định mức cao (Pull-up)

    switch(index) {
        case 0: // BUTTON_DEC -> Button 1 (PA0)
            state = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0);
            break;

        case 1: // BUTTON_INC -> Button 2 (PA1)
            state = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_1);
            break;

        case 2: // BUTTON_MODE -> Button 3 (PA4)
            state = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_4);
            break;

        case 3: // BUTTON_SAVE -> Button 4 (PB0)
            state = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_0);
            break;

        default:
            return BUTTON_RELEASED;
    }

    return (state == GPIO_PIN_RESET) ? BUTTON_PRESSED : BUTTON_RELEASED;
}

/**
 * @brief Hàm quét nút (Gọi trong Timer Interrupt mỗi 10ms)
 */
void button_reading(void) {
    for (uint8_t i = 0; i < NUM_BUTTONS; i++) {
        // 1. Đọc trạng thái thô
        button_current[i] = read_button_gpio(i);

        // 2. Chống rung (Debounce)
        if (button_current[i] == button_last[i]) {
            if (button_debounce_counter[i] < DEBOUNCE_TIME) {
                button_debounce_counter[i]++;
            } else if (button_debounce_counter[i] == DEBOUNCE_TIME) {
                button_debounce_counter[i]++;

                // Xác nhận trạng thái ổn định thay đổi
                if (button_current[i] != button_stable[i]) {
                    button_stable[i] = button_current[i];

                    // Bắt sườn lên (Nhấn xuống)
                    if (button_stable[i] == BUTTON_PRESSED) {
                        button_flag[i] = 1;
                        button_long_press_counter[i] = 0;
                    }
                }
            }
        } else {
            // Nhiễu -> Reset bộ đếm
            button_debounce_counter[i] = 0;
        }

        // 3. Xử lý nhấn giữ
        if (button_stable[i] == BUTTON_PRESSED) {
            if (button_long_press_counter[i] < 300) {
                button_long_press_counter[i]++;
            }
            if (button_long_press_counter[i] == 100) { // 1 giây
                button_long_press_flag[i] = 1;
            }
        } else {
            button_long_press_counter[i] = 0;
            button_long_press_flag[i] = 0;
        }

        button_last[i] = button_current[i];
    }
}

uint8_t is_button_pressed(uint8_t index) {
    if (index >= NUM_BUTTONS) return 0;
    if (button_flag[index] == 1) {
        button_flag[index] = 0;
        return 1;
    }
    return 0;
}

uint8_t is_button_long_pressed(uint8_t index) {
    if (index >= NUM_BUTTONS) return 0;
    if (button_long_press_flag[index] == 1) {
        button_long_press_flag[index] = 0;
        return 1;
    }
    return 0;
}
