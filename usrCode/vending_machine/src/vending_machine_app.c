#include "vending_machine/include/vending_machine_app.h"
#include "vending_machine/include/data_manager.h"
#include "vending_machine/include/ui_main.h"
#include "vending_machine/include/ui_login.h"
#include "vending_machine/include/ui_admin.h"
#include "lvgl/lvgl.h"
#include <stdio.h>

// 前向声明
static void on_admin_button_clicked(void);
static void show_login_screen(void);
static void show_main_screen(void);
static void show_admin_screen(void);
static void on_back_to_main(void);

// 页面导航函数
static void show_main_screen(void) {
    lv_obj_t *main_screen = ui_main_create();
    if (main_screen) {
        // 确保回调被设置（即使界面已存在）
        ui_main_set_admin_callback(on_admin_button_clicked);
        lv_scr_load(main_screen);
    }
}

static void show_login_screen(void) {
    printf("show_login_screen: called\n");
    lv_obj_t *login = ui_login_create();
    if (login) {
        printf("登录界面: 加载\n");
        lv_scr_load(login);
    } else {
        printf("登录界面: ERROR - 未找到登陆界面\n");
    }
}

static void show_admin_screen(void) {
    lv_obj_t *admin = ui_admin_create();
    if (admin) {
        lv_scr_load(admin);
    }
}

// 管理按钮回调：显示登录界面
static void on_admin_button_clicked(void) {
    printf("on_admin_button_clicked: called\n");
    show_login_screen();
}

// 返回前台回调：从管理界面返回主界面
static void on_back_to_main(void) {
    show_main_screen();
    // 刷新主界面以显示最新的商品信息
    ui_main_refresh();
}

// 登录检查回调（需要在主循环中定期检查）
void vending_machine_app_check_login(void) {
    int login_status = ui_login_check_auth();
    if (login_status == 1) {
        // 登录成功，切换到管理界面
        show_admin_screen();
        ui_login_destroy();
        // 设置返回前台的回调
        ui_admin_set_back_callback(on_back_to_main);
    } else if (login_status == -1) {
        // 取消登录，返回主界面
        show_main_screen();
        ui_login_destroy();}

}

// 启动自动售货机应用
void vending_machine_app_start(void) {
    // 初始化数据管理器
    if (data_init() != 0) {
        printf("Error: Failed to initialize data manager\n");
        return;
    }
    
    // 创建前台主界面
    ui_main_create();
    
    // 设置管理按钮回调
    ui_main_set_admin_callback(on_admin_button_clicked);
    
    printf("自动售货机应用启动成功\n");
}

