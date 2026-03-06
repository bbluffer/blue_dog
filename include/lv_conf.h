/**
 * LVGL 配置（供 IntelliSense 与编译使用）
 * 与 platformio.ini 中 -DLV_CONF_INCLUDE_SIMPLE 配合，从 include 路径包含此文件
 */
#ifndef LV_CONF_H
#define LV_CONF_H

#include <stdint.h>

#define LV_COLOR_DEPTH 32
#define LV_TICK_CUSTOM 1
#if LV_TICK_CUSTOM
#define LV_TICK_CUSTOM_INCLUDE "Arduino.h"
#define LV_TICK_CUSTOM_SYS_TIME_EXPR (millis())
#endif

/* 本工程用到的控件：arc、label、line（嘴巴） */
#define LV_USE_ARC   1
#define LV_USE_LABEL 1
#define LV_USE_LINE  1

#endif /* LV_CONF_H */
