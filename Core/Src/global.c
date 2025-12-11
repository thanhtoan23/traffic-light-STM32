/* global.c - cleaned */

#include "global.h"

Mode_t        g_mode         = MODE_NORMAL;
ConfigItem_t  g_config_item  = CONFIG_ITEM_RED;
ConfigError_t g_config_error = CONFIG_OK;

Color_t       g_color_dir1 = GREEN;
Color_t       g_color_dir2 = RED;

TimeTriple_t  g_time_cfg = {
    .red    = 5,   // R
    .yellow = 2,   // Y
    .green  = 3    // G
};
TimeTriple_t  g_time_runtime1 = {
    .red    = 5,
    .yellow = 0,
    .green  = 3
};

TimeTriple_t  g_time_runtime2 = {
    .red    = 5,
    .yellow = 0,
    .green  = 3
};

TimeTriple_t  g_time_preview = {
    .red    = 5,
    .yellow = 2,
    .green  = 3
};
