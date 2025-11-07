#ifndef UI_LOGIN_H
#define UI_LOGIN_H

#include "lvgl/lvgl.h"


static lv_obj_t *login_screen = NULL;
static lv_obj_t *username_ta = NULL;
static lv_obj_t *password_ta = NULL;
static lv_obj_t *keyboard = NULL;
static int login_result = 0;
static void (*cancel_callback)(void) = NULL; // 取消按钮回调函数



// 创建登录界面
lv_obj_t* ui_login_create(void);

// 检查登录状态（返回1表示成功，0表示失败）
int ui_login_check_auth(void);

// 销毁登录界面
void ui_login_destroy(void);

// 获取登录界面的屏幕对象
lv_obj_t* ui_login_get_screen(void);

// 设置取消按钮回调函数（用于返回前台界面）
void ui_login_set_cancel_callback(void (*callback)(void));

#endif // UI_LOGIN_H

