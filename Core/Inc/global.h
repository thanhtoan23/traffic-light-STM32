#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include "main.h"
#include <stdint.h>

typedef enum {
    MODE_NORMAL = 0,
    MODE_CONFIG
} Mode_t;

typedef enum {
    CONFIG_ITEM_RED = 0,
    CONFIG_ITEM_YELLOW,
    CONFIG_ITEM_GREEN
} ConfigItem_t;

typedef enum {
    RED = 0,
    YELLOW,
    GREEN
} Color_t;

typedef enum {
    CONFIG_OK = 0,
    CONFIG_ERR_RED_LE_YELLOW,
    CONFIG_ERR_RED_LE_GREEN,
    CONFIG_ERR_RED_NE_Y_PLUS_G
} ConfigError_t;

typedef struct {
    uint8_t red;
    uint8_t yellow;
    uint8_t green;
} TimeTriple_t;

extern Mode_t        g_mode;
extern ConfigItem_t  g_config_item;
extern ConfigError_t g_config_error;

extern Color_t       g_color_dir1;
extern Color_t       g_color_dir2;

extern TimeTriple_t  g_time_cfg;
extern TimeTriple_t  g_time_runtime1;
extern TimeTriple_t  g_time_runtime2;
extern TimeTriple_t  g_time_preview;


#endif /* INC_GLOBAL_H_ */
