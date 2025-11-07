#ifndef UI_UTILS_H
#define UI_UTILS_H

#include "lvgl/lvgl.h"
#include "vending_machine/include/ui_fonts.h"

// 创建带字体的标签
lv_obj_t* ui_utils_create_label(lv_obj_t *parent, const char *text, lv_font_t *font, 
                                 lv_align_t align, lv_coord_t x_ofs, lv_coord_t y_ofs);

// 创建带字体的按钮（带标签）
lv_obj_t* ui_utils_create_button(lv_obj_t *parent, const char *text, lv_font_t *font,
                                 lv_coord_t width, lv_coord_t height, 
                                 lv_align_t align, lv_coord_t x_ofs, lv_coord_t y_ofs,
                                 lv_color_t bg_color, lv_color_t text_color,
                                 lv_event_cb_t event_cb, void *user_data);

// 创建带字体的输入框
lv_obj_t* ui_utils_create_textarea(lv_obj_t *parent, lv_coord_t width, lv_coord_t height,
                                   lv_align_t align, lv_coord_t x_ofs, lv_coord_t y_ofs,
                                   lv_font_t *font, const char *placeholder,
                                   int max_length, bool one_line, bool password_mode,
                                   const char *accepted_chars,
                                   lv_event_cb_t focus_cb);

// 创建标准行容器（用于列表项）
lv_obj_t* ui_utils_create_row_container(lv_obj_t *parent, lv_coord_t width, lv_coord_t height,
                                        lv_coord_t x, lv_coord_t y);

// 创建表头容器
lv_obj_t* ui_utils_create_header_container(lv_obj_t *parent, lv_coord_t width, lv_coord_t height,
                                          lv_coord_t x, lv_coord_t y);

// 隐藏键盘的通用函数
void ui_utils_hide_keyboard(lv_obj_t *keyboard);

// 设置全局键盘对象（用于输入框焦点事件）
void ui_utils_set_keyboard(lv_obj_t *keyboard);

// 输入框焦点事件处理（通用版本）
void ui_utils_ta_event_cb(lv_event_t *e);

#endif // UI_UTILS_H

