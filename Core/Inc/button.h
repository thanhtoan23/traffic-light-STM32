#ifndef INC_BUTTON_H_
#define INC_BUTTON_H_

#include "main.h"

#define BUTTON_COUNT 3

void getKeyInput(void);
int is_button_pressed(int index);
int is_button_long_pressed(int index);
int is_button_hold(int index);

#endif /* INC_BUTTON_H_ */
