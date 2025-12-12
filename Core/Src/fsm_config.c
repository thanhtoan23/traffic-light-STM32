#include "fsm_config.h"
#include "fsm_normal.h"
#include "lcd.h"
#include "button.h"

static void validate_config_values(void) {
    g_config_error = CONFIG_OK;

    if (g_time_preview.red <= g_time_preview.yellow) {
        g_config_error = CONFIG_ERR_RED_LE_YELLOW;
    } else if (g_time_preview.red <= g_time_preview.green) {
        g_config_error = CONFIG_ERR_RED_LE_GREEN;
    } else if (g_time_preview.red != (uint8_t)(g_time_preview.yellow + g_time_preview.green)) {
        g_config_error = CONFIG_ERR_RED_NE_Y_PLUS_G;
    }
}

static void lcd_draw_config_screen(void) {
    if (g_mode != MODE_CONFIG) return;

    if (g_config_error != CONFIG_OK) {
        lcd_clear_display();

        lcd_goto_XY(0, 0);
        lcd_send_string("CCONFIG ERR");

        lcd_goto_XY(1, 0);
        switch (g_config_error) {
        case CONFIG_ERR_RED_LE_YELLOW:
            lcd_send_string("RED<=YELLOW");
            break;
        case CONFIG_ERR_RED_LE_GREEN:
            lcd_send_string("RED<=GREEN ");
            break;
        case CONFIG_ERR_RED_NE_Y_PLUS_G:
            lcd_send_string("R!=Y+G    ");
            break;
        default:
            lcd_send_string("UNKNOWNERR");
            break;
        }
        return;
    }

    lcd_clear_display();

    lcd_goto_XY(0, 0);
    lcd_send_string("CCONFIG ");

    switch (g_config_item) {
    case CONFIG_ITEM_RED:
        lcd_send_string("RED   ");
        break;
    case CONFIG_ITEM_YELLOW:
        lcd_send_string("YEL   ");
        break;
    case CONFIG_ITEM_GREEN:
        lcd_send_string("GRN   ");
        break;
    default:
        lcd_send_string("???   ");
        break;
    }

    lcd_goto_XY(1, 0);
    lcd_send_string("TIME = ");

    uint8_t value = 0;
    switch (g_config_item) {
    case CONFIG_ITEM_RED:
        value = g_time_preview.red;
        break;
    case CONFIG_ITEM_YELLOW:
        value = g_time_preview.yellow;
        break;
    case CONFIG_ITEM_GREEN:
        value = g_time_preview.green;
        break;
    default:
        value = 0;
        break;
    }

    if (value > 99) value = 99;

    lcd_send_number(value < 10 ? 0 : value / 10);
    lcd_send_number(value % 10);
    lcd_send_string("s  ");
}

static void adjust_value(uint8_t *v) {
    if (v == NULL) return;

    uint8_t old = *v;

    if (is_button_long_pressed(1)) {
        *v = 1;
    } else if (is_button_hold(1)) {
        (*v)++;
        if (*v >= 100) *v = 1;
    } else if (is_button_pressed(1)) {
        (*v)++;
        if (*v >= 100) *v = 1;
    }

    if (*v != old) {
        g_config_error = CONFIG_OK;
    }
}

void fsm_config(void) {
    if (g_mode != MODE_CONFIG) return;

    if (is_button_pressed(0)) {
        g_mode         = MODE_NORMAL;
        g_config_item  = CONFIG_ITEM_RED;
        g_config_error = CONFIG_OK;
        return;
    }

    switch (g_config_item) {
    case CONFIG_ITEM_RED:
        adjust_value(&g_time_preview.red);
        break;
    case CONFIG_ITEM_YELLOW:
        adjust_value(&g_time_preview.yellow);
        break;
    case CONFIG_ITEM_GREEN:
        adjust_value(&g_time_preview.green);
        break;
    default:
        break;
    }

    if (is_button_pressed(2)) {
        if (g_config_item != CONFIG_ITEM_GREEN) {
            g_config_item++;
            g_config_error = CONFIG_OK;
        } else {
            validate_config_values();

            if (g_config_error == CONFIG_OK) {
                g_time_cfg     = g_time_preview;
                g_mode         = MODE_NORMAL;
                g_config_item  = CONFIG_ITEM_RED;
            } else {
                g_time_preview = g_time_cfg;
            }
        }
    }

    lcd_draw_config_screen();
}

void blink_config_light(void) {
    static uint8_t blink_on = 0;

    if (g_mode != MODE_CONFIG) return;

    blink_on ^= 1;

    Color_t color = RED;
    switch (g_config_item) {
    case CONFIG_ITEM_RED:    color = RED;    break;
    case CONFIG_ITEM_YELLOW: color = YELLOW; break;
    case CONFIG_ITEM_GREEN:  color = GREEN;  break;
    default:                 color = RED;    break;
    }

    set_led_dir1(color, blink_on);
    set_led_dir2(color, blink_on);
}
