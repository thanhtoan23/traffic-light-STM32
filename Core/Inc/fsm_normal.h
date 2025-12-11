/*
 * fsm_normal_state.h
 */

#ifndef INC_FSM_NORMAL_STATE_H_
#define INC_FSM_NORMAL_STATE_H_

#include "global.h"
#include "lcd.h"
#include "button.h"

void fsm_normal(void);
void fsm_mode(void);

void set_led_dir1(Color_t color, uint8_t on);
void set_led_dir2(Color_t color, uint8_t on);

#endif /* INC_FSM_NORMAL_STATE_H_ */
