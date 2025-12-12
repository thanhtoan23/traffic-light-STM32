#include "button.h"

#define NORMAL_STATE  GPIO_PIN_SET
#define PRESSED_STATE GPIO_PIN_RESET

#define LONG_PRESS_TIME_COUNT       100
#define AUTO_INCREASE_TIME_COUNT    20

static GPIO_TypeDef* button_port[BUTTON_COUNT] = {
    BUT1_GPIO_Port,
    BUT2_GPIO_Port,
    BUT3_GPIO_Port
};

static uint16_t button_pin[BUTTON_COUNT] = {
    BUT1_Pin,
    BUT2_Pin,
    BUT3_Pin
};

static int KeyReg0[BUTTON_COUNT] = {NORMAL_STATE, NORMAL_STATE, NORMAL_STATE};
static int KeyReg1[BUTTON_COUNT] = {NORMAL_STATE, NORMAL_STATE, NORMAL_STATE};
static int KeyReg2[BUTTON_COUNT] = {NORMAL_STATE, NORMAL_STATE, NORMAL_STATE};
static int KeyReg3[BUTTON_COUNT] = {NORMAL_STATE, NORMAL_STATE, NORMAL_STATE};

static int button_flag[BUTTON_COUNT];
static int button_long_pressed_flag[BUTTON_COUNT];
static int button_hold_flag[BUTTON_COUNT];

static int long_press_counter[BUTTON_COUNT];
static int auto_inc_counter[BUTTON_COUNT];

void getKeyInput(void) {
    for (int i = 0; i < BUTTON_COUNT; i++) {
        KeyReg0[i] = KeyReg1[i];
        KeyReg1[i] = KeyReg2[i];
        KeyReg2[i] = HAL_GPIO_ReadPin(button_port[i], button_pin[i]);

        if (KeyReg0[i] == KeyReg1[i] && KeyReg1[i] == KeyReg2[i]) {
            if (KeyReg3[i] != KeyReg2[i]) {
                KeyReg3[i] = KeyReg2[i];
                if (KeyReg3[i] == PRESSED_STATE) {
                    button_flag[i] = 1;
                    button_long_pressed_flag[i] = 0;
                    button_hold_flag[i] = 0;
                    long_press_counter[i] = LONG_PRESS_TIME_COUNT;
                    auto_inc_counter[i] = 0;
                } else {
                    long_press_counter[i] = 0;
                    auto_inc_counter[i] = 0;
                }
            } else {
                if (KeyReg3[i] == PRESSED_STATE) {
                    if (long_press_counter[i] > 0) {
                        long_press_counter[i]--;
                        if (long_press_counter[i] == 0) {
                            button_long_pressed_flag[i] = 1;
                            auto_inc_counter[i] = AUTO_INCREASE_TIME_COUNT;
                        }
                    } else {
                        if (auto_inc_counter[i] > 0) {
                            auto_inc_counter[i]--;
                            if (auto_inc_counter[i] == 0) {
                                button_hold_flag[i] = 1;
                                auto_inc_counter[i] = AUTO_INCREASE_TIME_COUNT;
                            }
                        }
                    }
                }
            }
        }
    }
}

int is_button_pressed(int index) {
    if (index < 0 || index >= BUTTON_COUNT) return 0;
    if (button_flag[index]) {
        button_flag[index] = 0;
        return 1;
    }
    return 0;
}

int is_button_long_pressed(int index) {
    if (index < 0 || index >= BUTTON_COUNT) return 0;
    if (button_long_pressed_flag[index]) {
        button_long_pressed_flag[index] = 0;
        return 1;
    }
    return 0;
}

int is_button_hold(int index) {
    if (index < 0 || index >= BUTTON_COUNT) return 0;
    if (button_hold_flag[index]) {
        button_hold_flag[index] = 0;
        return 1;
    }
    return 0;
}
