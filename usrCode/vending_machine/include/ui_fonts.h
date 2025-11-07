#ifndef UI_FONTS_H
#define UI_FONTS_H

#include "lvgl/lvgl.h"

// SimKai 字体变量声明（外部可见）
extern lv_font_t *simkai_font_12;
extern lv_font_t *simkai_font_14;
extern lv_font_t *simkai_font_16;
extern lv_font_t *simkai_font_18;
extern lv_font_t *simkai_font_20;

// 初始化 SimKai 字体（统一入口）
void ui_fonts_init(void);

#endif // UI_FONTS_H

