#include "vending_machine/include/ui_login.h"
#include "vending_machine/include/csv_handler.h"
#include "vending_machine/include/ui_fonts.h"
#include "vending_machine/include/ui_utils.h"
#include "lvgl/src/widgets/keyboard/lv_keyboard.h"
#include "lvgl/src/widgets/msgbox/lv_msgbox.h"
#include <stdio.h>
#include <string.h>
#include <stdbool.h>


// 为msgbox设置SimKai字体
static void set_msgbox_font(lv_obj_t *msgbox) {
    if (!msgbox) return;
    lv_obj_t *title = lv_msgbox_get_title(msgbox);
    lv_obj_t *text = lv_msgbox_get_text(msgbox);
    if (title && simkai_font_16) {
        lv_obj_set_style_text_font(title, simkai_font_16, 0);
    }
    if (text && simkai_font_14) {
        lv_obj_set_style_text_font(text, simkai_font_14, 0);
    }
}

// 输入框焦点事件处理（用于显示/隐藏键盘）
static void ta_event_cb(lv_event_t *e) {
    ui_utils_ta_event_cb(e);
}

// 登录按钮事件处理
static void login_btn_event_handler(lv_event_t *e) {
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_CLICKED) {
        ui_utils_hide_keyboard(keyboard);
        
        const char *username = lv_textarea_get_text(username_ta);
        const char *password = lv_textarea_get_text(password_ta);
        
        // 验证输入
        if (!username || strlen(username) == 0) {
            lv_obj_t *msgbox = lv_msgbox_create(NULL, "提示", "请输入用户名", NULL, true);
            lv_obj_center(msgbox);
            set_msgbox_font(msgbox);
            printf("登录失败: 账号不正确\n");
            return;
        }
        
        if (!password || strlen(password) == 0) {
            lv_obj_t *msgbox = lv_msgbox_create(NULL, "提示", "请输入密码", NULL, true);
            lv_obj_center(msgbox);
            set_msgbox_font(msgbox);
            printf("登录失败: 密码不正确\n");
            return;
        }
        
        if (csv_verify_user(username, password)) {
            login_result = 1;
            printf("Login successful\n");

        } else {
            login_result = 0;
            // 显示错误提示
            lv_obj_t *msgbox = lv_msgbox_create(NULL, "登录失败", "用户名或密码错误", NULL, true);
            lv_obj_center(msgbox);
            set_msgbox_font(msgbox);
            printf("登录失败\n");
        }
    }
}

// 取消按钮事件处理
static void cancel_btn_event_handler(lv_event_t *e) {
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_CLICKED) {
        ui_utils_hide_keyboard(keyboard);
        login_result = -1; // 取消登录
        printf("Login cancelled\n");
        
        // 调用回调函数返回前台界面
        if (cancel_callback) {
            cancel_callback();
        }
    }
}

// 创建登录界面
lv_obj_t* ui_login_create(void) {
    if (login_screen) {
        return login_screen;
    }
    
    // 初始化字体
    ui_fonts_init();
    
    // 重置登录结果
    login_result = 0;
    
    // 创建登录屏幕
    login_screen = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(login_screen, lv_color_hex(0xF0F0F0), 0);
    lv_obj_set_style_border_width(login_screen, 0, 0);
    
    // 标题
    lv_obj_t *title = ui_utils_create_label(login_screen, "后台管理系统", simkai_font_20, 
                                            LV_ALIGN_TOP_MID, 0, 50);
    lv_obj_set_style_text_color(title, lv_color_hex(0x2196F3), 0);
    
    // 用户名标签
    ui_utils_create_label(login_screen, "用户名:", simkai_font_16, LV_ALIGN_TOP_MID, -150, 120);
    
    // 用户名输入框
    username_ta = ui_utils_create_textarea(login_screen, 300, 40, LV_ALIGN_TOP_MID, 0, 160,
                                           simkai_font_14, "请输入用户名", 32, true, false,
                                           NULL, ta_event_cb);
    
    // 密码标签
    ui_utils_create_label(login_screen, "密码:", simkai_font_16, LV_ALIGN_TOP_MID, -150, 220);
    
    // 密码输入框
    password_ta = ui_utils_create_textarea(login_screen, 300, 40, LV_ALIGN_TOP_MID, 0, 260,
                                          simkai_font_14, "请输入密码", 32, true, true,
                                          NULL, ta_event_cb);
    
    // 登录按钮
    ui_utils_create_button(login_screen, "登录", simkai_font_18, 120, 45,
                          LV_ALIGN_TOP_MID, -70, 330,
                          lv_color_hex(0x4CAF50), lv_color_white(),
                          login_btn_event_handler, NULL);
    
    // 取消按钮
    ui_utils_create_button(login_screen, "取消", simkai_font_18, 120, 45,
                          LV_ALIGN_TOP_MID, 70, 330,
                          lv_color_hex(0x9E9E9E), lv_color_white(),
                          cancel_btn_event_handler, NULL);
    
    // 创建虚拟键盘
    keyboard = lv_keyboard_create(login_screen);
    lv_obj_set_size(keyboard, 800, 180);
    lv_obj_align(keyboard, LV_ALIGN_BOTTOM_MID, 0, 0);
    // 初始状态隐藏键盘
    lv_obj_add_flag(keyboard, LV_OBJ_FLAG_HIDDEN);
    // 设置键盘模式为文本模式
    lv_keyboard_set_mode(keyboard, LV_KEYBOARD_MODE_TEXT_LOWER);
    // 设置键盘对象用于输入框焦点事件
    ui_utils_set_keyboard(keyboard);
    
    return login_screen;
}

// 检查登录状态
int ui_login_check_auth(void) {
    return login_result;
}

// 销毁登录界面
void ui_login_destroy(void) {
    if (login_screen) {
        lv_obj_del(login_screen);
        login_screen = NULL;
    }
    username_ta = NULL;
    password_ta = NULL;
    keyboard = NULL;
    login_result = 0;
}

// 获取登录界面屏幕
lv_obj_t* ui_login_get_screen(void) {
    return login_screen;
}

// 设置取消按钮回调函数
void ui_login_set_cancel_callback(void (*callback)(void)) {
    cancel_callback = callback;
}

