#include "vending_machine/include/ui_utils.h"
#include "lvgl/src/widgets/keyboard/lv_keyboard.h"
#include <string.h>

// 创建带字体的标签
lv_obj_t* ui_utils_create_label(lv_obj_t *parent, const char *text, lv_font_t *font, 
                                 lv_align_t align, lv_coord_t x_ofs, lv_coord_t y_ofs) {
    lv_obj_t *label = lv_label_create(parent);
    if (text) {
        lv_label_set_text(label, text);
    }
    if (font) {
        lv_obj_set_style_text_font(label, font, 0);
    }
    if (align != LV_ALIGN_DEFAULT) {
        lv_obj_align(label, align, x_ofs, y_ofs);
    }
    return label;
}

// 创建带字体的按钮（带标签）
lv_obj_t* ui_utils_create_button(lv_obj_t *parent, const char *text, lv_font_t *font,
                                 lv_coord_t width, lv_coord_t height, 
                                 lv_align_t align, lv_coord_t x_ofs, lv_coord_t y_ofs,
                                 lv_color_t bg_color, lv_color_t text_color,
                                 lv_event_cb_t event_cb, void *user_data) {
    lv_obj_t *btn = lv_btn_create(parent);
    lv_obj_set_size(btn, width, height);
    if (align != LV_ALIGN_DEFAULT) {
        lv_obj_align(btn, align, x_ofs, y_ofs);
    }
    if (bg_color.full != 0) {
        lv_obj_set_style_bg_color(btn, bg_color, 0);
    }
    
    if (text) {
        lv_obj_t *label = lv_label_create(btn);
        lv_label_set_text(label, text);
        if (font) {
            lv_obj_set_style_text_font(label, font, 0);
        }
        if (text_color.full != 0) {
            lv_obj_set_style_text_color(label, text_color, 0);
        }
        lv_obj_center(label);
    }
    
    if (event_cb) {
        lv_obj_add_event_cb(btn, event_cb, LV_EVENT_CLICKED, user_data);
    }
    
    return btn;
}

// 创建带字体的输入框
lv_obj_t* ui_utils_create_textarea(lv_obj_t *parent, lv_coord_t width, lv_coord_t height,
                                   lv_align_t align, lv_coord_t x_ofs, lv_coord_t y_ofs,
                                   lv_font_t *font, const char *placeholder,
                                   int max_length, bool one_line, bool password_mode,
                                   const char *accepted_chars,
                                   lv_event_cb_t focus_cb) {
    lv_obj_t *ta = lv_textarea_create(parent);
    lv_obj_set_size(ta, width, height);
    if (align != LV_ALIGN_DEFAULT) {
        lv_obj_align(ta, align, x_ofs, y_ofs);
    }
    if (font) {
        lv_obj_set_style_text_font(ta, font, 0);
    }
    if (placeholder) {
        lv_textarea_set_placeholder_text(ta, placeholder);
    }
    if (max_length > 0) {
        lv_textarea_set_max_length(ta, max_length);
    }
    if (one_line) {
        lv_textarea_set_one_line(ta, true);
    }
    if (password_mode) {
        lv_textarea_set_password_mode(ta, true);
        // 显式设置密码显示字符为星号，避免显示为框框
        lv_textarea_set_password_bullet(ta, "*");
    }
    if (accepted_chars) {
        lv_textarea_set_accepted_chars(ta, accepted_chars);
    }
    if (focus_cb) {
        lv_obj_add_event_cb(ta, focus_cb, LV_EVENT_FOCUSED, NULL);
        lv_obj_add_event_cb(ta, focus_cb, LV_EVENT_DEFOCUSED, NULL);
    }
    return ta;
}

// 创建标准行容器（用于列表项）
lv_obj_t* ui_utils_create_row_container(lv_obj_t *parent, lv_coord_t width, lv_coord_t height,
                                        lv_coord_t x, lv_coord_t y) {
    lv_obj_t *row = lv_obj_create(parent);
    lv_obj_set_size(row, width, height);
    lv_obj_set_pos(row, x, y);
    lv_obj_set_style_bg_color(row, lv_color_white(), 0);
    lv_obj_set_style_border_width(row, 1, 0);
    lv_obj_set_style_border_color(row, lv_color_hex(0xCCCCCC), 0);
    lv_obj_set_style_pad_all(row, 5, 0);
    return row;
}

// 创建表头容器
lv_obj_t* ui_utils_create_header_container(lv_obj_t *parent, lv_coord_t width, lv_coord_t height,
                                          lv_coord_t x, lv_coord_t y) {
    lv_obj_t *header = lv_obj_create(parent);
    lv_obj_set_size(header, width, height);
    lv_obj_set_pos(header, x, y);
    lv_obj_set_style_bg_color(header, lv_color_hex(0xE0E0E0), 0);
    lv_obj_set_style_border_width(header, 1, 0);
    lv_obj_set_style_border_color(header, lv_color_hex(0xCCCCCC), 0);
    lv_obj_set_style_pad_all(header, 5, 0);
    lv_obj_clear_flag(header, LV_OBJ_FLAG_SCROLLABLE);
    return header;
}

// 隐藏键盘的通用函数
void ui_utils_hide_keyboard(lv_obj_t *keyboard) {
    if (keyboard) {
        lv_keyboard_set_textarea(keyboard, NULL);
        lv_obj_add_flag(keyboard, LV_OBJ_FLAG_HIDDEN);
    }
}

// 输入框焦点事件处理（通用版本，需要外部提供keyboard指针）
// 注意：这个函数需要配合一个全局的keyboard变量或通过user_data传递
static lv_obj_t *g_keyboard = NULL;

void ui_utils_set_keyboard(lv_obj_t *keyboard) {
    g_keyboard = keyboard;
}

void ui_utils_ta_event_cb(lv_event_t *e) {
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t *ta = lv_event_get_target(e);
    
    if (code == LV_EVENT_FOCUSED) {
        // 输入框获得焦点，显示键盘并关联
        if (g_keyboard) {
            lv_keyboard_set_textarea(g_keyboard, ta);
            lv_obj_clear_flag(g_keyboard, LV_OBJ_FLAG_HIDDEN);
            lv_obj_move_foreground(g_keyboard);
        }
    }
    
    if (code == LV_EVENT_DEFOCUSED) {
        // 输入框失去焦点，隐藏键盘
        if (g_keyboard) {
            lv_keyboard_set_textarea(g_keyboard, NULL);
            lv_obj_add_flag(g_keyboard, LV_OBJ_FLAG_HIDDEN);
        }
    }
}

