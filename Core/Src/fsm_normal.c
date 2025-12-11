#include "fsm_config.h"
#include "fsm_normal.h"
#include "lcd.h"


void set_led_dir1(Color_t color, uint8_t on)
{
    if (!on) {
        HAL_GPIO_WritePin(A1_GPIO_Port, A1_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(B1_GPIO_Port, B1_Pin, GPIO_PIN_RESET);
        return;
    }

    switch (color) {
    case RED:
        HAL_GPIO_WritePin(A1_GPIO_Port, A1_Pin, GPIO_PIN_SET);
        HAL_GPIO_WritePin(B1_GPIO_Port, B1_Pin, GPIO_PIN_SET);
        break;
    case YELLOW:
        HAL_GPIO_WritePin(A1_GPIO_Port, A1_Pin, GPIO_PIN_SET);
        HAL_GPIO_WritePin(B1_GPIO_Port, B1_Pin, GPIO_PIN_RESET);
        break;
    case GREEN:
        HAL_GPIO_WritePin(A1_GPIO_Port, A1_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(B1_GPIO_Port, B1_Pin, GPIO_PIN_SET);
        break;
    default:
        HAL_GPIO_WritePin(A1_GPIO_Port, A1_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(B1_GPIO_Port, B1_Pin, GPIO_PIN_RESET);
        break;
    }
}

void set_led_dir2(Color_t color, uint8_t on)
{
    if (!on) {
        HAL_GPIO_WritePin(A2_GPIO_Port, A2_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(B2_GPIO_Port, B2_Pin, GPIO_PIN_RESET);
        return;
    }

    switch (color) {
    case RED:
        HAL_GPIO_WritePin(A2_GPIO_Port, A2_Pin, GPIO_PIN_SET);
        HAL_GPIO_WritePin(B2_GPIO_Port, B2_Pin, GPIO_PIN_SET);
        break;
    case YELLOW:
        HAL_GPIO_WritePin(A2_GPIO_Port, A2_Pin, GPIO_PIN_SET);
        HAL_GPIO_WritePin(B2_GPIO_Port, B2_Pin, GPIO_PIN_RESET);
        break;
    case GREEN:
        HAL_GPIO_WritePin(A2_GPIO_Port, A2_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(B2_GPIO_Port, B2_Pin, GPIO_PIN_SET);
        break;
    default:
        HAL_GPIO_WritePin(A2_GPIO_Port, A2_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(B2_GPIO_Port, B2_Pin, GPIO_PIN_RESET);
        break;
    }
}

static void lcd_draw_normal_screen(void)
{
    if (g_mode != MODE_NORMAL) return;

    char   c1 = 'R', c2 = 'R';
    uint8_t t1 = 0,  t2 = 0;

    // Hướng 1
    switch (g_color_dir1) {
    case RED:
        c1 = 'R';
        t1 = g_time_runtime1.red + 1;
        break;
    case YELLOW:
        c1 = 'Y';
        t1 = g_time_runtime1.yellow + 1;
        break;
    case GREEN:
        c1 = 'G';
        t1 = g_time_runtime1.green + 1;
        break;
    }

    // Hướng 2
    switch (g_color_dir2) {
    case RED:
        c2 = 'R';
        t2 = g_time_runtime2.red + 1;
        break;
    case YELLOW:
        c2 = 'Y';
        t2 = g_time_runtime2.yellow + 1;
        break;
    case GREEN:
        c2 = 'G';
        t2 = g_time_runtime2.green + 1;
        break;
    }

    // Row 1
    lcd_goto_XY(0,0);
    lcd_send_string("TRAFFIC LIGHT   ");

    // Row 2
    lcd_goto_XY(1,0);

    // TL1
    lcd_send_data(c1);
    lcd_send_string(": ");
    lcd_send_number(t1 < 10 ? 0 : t1 / 10);
    lcd_send_number(t1 % 10);

    lcd_send_string("   ");

    // TL2
    lcd_send_data(c2);
    lcd_send_string(": ");
    lcd_send_number(t2 < 10 ? 0 : t2 / 10);
    lcd_send_number(t2 % 10);
}


void fsm_mode(void)
{
    if (is_button_pressed(0))
    {
        if (g_mode == MODE_NORMAL)
        {
            g_mode         = MODE_CONFIG;
            g_config_item  = CONFIG_ITEM_RED;
            g_config_error = CONFIG_OK;
            g_time_preview = g_time_cfg;
        }
        else if (g_mode == MODE_CONFIG)
        {
            g_mode         = MODE_NORMAL;
            g_config_error = CONFIG_OK;
            g_time_preview.red    = 1;
            g_time_preview.yellow = 1;
            g_time_preview.green  = 1;
        }
        else
        {
            g_mode = MODE_NORMAL;
        }
    }

//    lcd_draw_normal_screen();
}

//static void reload_all_counters(void)
//{
//    g_time_runtime1.red    = (g_time_cfg.red    > 0) ? (g_time_cfg.red    - 1) : 0;
//    g_time_runtime1.yellow = (g_time_cfg.yellow > 0) ? (g_time_cfg.yellow - 1) : 0;
//    g_time_runtime1.green  = (g_time_cfg.green  > 0) ? (g_time_cfg.green  - 1) : 0;
//
//    g_time_runtime2 = g_time_runtime1;
//}

void fsm_normal(void)
{
    static uint8_t s_initialized = 0;
    static uint8_t s_phase       = 0;
    static uint8_t s_phase_count = 0;

    if (g_mode != MODE_NORMAL)
        return;

    if (!s_initialized)
    {
        s_initialized = 1;

        s_phase = 0;
        s_phase_count = (g_time_cfg.green > 0) ? (g_time_cfg.green - 1) : 0;

        g_color_dir1 = GREEN;
        g_color_dir2 = RED;

        g_time_runtime1.red    = (g_time_cfg.red    > 0) ? (g_time_cfg.red    - 1) : 0;
        g_time_runtime1.yellow = (g_time_cfg.yellow > 0) ? (g_time_cfg.yellow - 1) : 0;
        g_time_runtime1.green  = s_phase_count;
        g_time_runtime2        = g_time_runtime1;
    }

    if (g_time_cfg.red == 0 || g_time_cfg.yellow == 0 || g_time_cfg.green == 0)
        return;

    switch (s_phase)
    {
    case 0:
        g_color_dir1 = GREEN;
        g_color_dir2 = RED;
        set_led_dir1(GREEN, 1);
        set_led_dir2(RED,   1);
        break;

    case 1:
        g_color_dir1 = YELLOW;
        g_color_dir2 = RED;
        set_led_dir1(YELLOW, 1);
        set_led_dir2(RED,    1);
        break;

    case 2:
        g_color_dir1 = RED;
        g_color_dir2 = GREEN;
        set_led_dir1(RED,   1);
        set_led_dir2(GREEN, 1);
        break;

    default:
        g_color_dir1 = RED;
        g_color_dir2 = YELLOW;
        set_led_dir1(RED,    1);
        set_led_dir2(YELLOW, 1);
        break;
    }

    g_time_runtime1.red    = 0;
    g_time_runtime1.yellow = 0;
    g_time_runtime1.green  = 0;
    g_time_runtime2.red    = 0;
    g_time_runtime2.yellow = 0;
    g_time_runtime2.green  = 0;

    switch (s_phase)
    {
    case 0:
    {
        g_time_runtime1.green = s_phase_count;

        uint8_t rem_g = s_phase_count + 1;
        uint8_t rem_y = g_time_cfg.yellow;
        uint8_t total = rem_g + rem_y;
        g_time_runtime2.red = (total > 0) ? (total - 1) : 0;
        break;
    }

    case 1:
    {
        g_time_runtime1.yellow = s_phase_count;

        uint8_t rem_y = s_phase_count + 1;
        g_time_runtime2.red = (rem_y > 0) ? (rem_y - 1) : 0;
        break;
    }

    case 2:
    {
        g_time_runtime2.green = s_phase_count;

        uint8_t rem_g = s_phase_count + 1;
        uint8_t rem_y = g_time_cfg.yellow;
        uint8_t total = rem_g + rem_y;
        g_time_runtime1.red = (total > 0) ? (total - 1) : 0;
        break;
    }

    case 3:
    default:
    {
        g_time_runtime2.yellow = s_phase_count;

        uint8_t rem_y = s_phase_count + 1;
        g_time_runtime1.red = (rem_y > 0) ? (rem_y - 1) : 0;
        break;
    }
    }

    if (s_phase_count == 0)
    {
        s_phase = (s_phase + 1) % 4;

        if (s_phase == 0 || s_phase == 2)
        {
            s_phase_count = (g_time_cfg.green > 0) ? (g_time_cfg.green - 1) : 0;
        }
        else
        {
            s_phase_count = (g_time_cfg.yellow > 0) ? (g_time_cfg.yellow - 1) : 0;
        }
    }
    else
    {
        s_phase_count--;
    }

    lcd_draw_normal_screen();
}

