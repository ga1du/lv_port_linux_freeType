#include "vending_machine/include/ui_admin.h"
#include "vending_machine/include/data_manager.h"
#include "vending_machine/include/types.h"
#include "vending_machine/include/csv_handler.h"
#include "vending_machine/include/ui_fonts.h"
#include "vending_machine/include/ui_utils.h"
#include "lvgl/src/widgets/keyboard/lv_keyboard.h"
#include "lvgl/lvgl.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>


// 前向声明
static void refresh_users_page(void);
static void refresh_sales_page(void);

// 输入框焦点事件处理（用于显示/隐藏键盘，带对话框位置调整）
static void ta_event_cb(lv_event_t *e) {
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t *ta = lv_event_get_target(e);
    
    if (code == LV_EVENT_FOCUSED) {
        // 输入框获得焦点，显示键盘并关联
        if (keyboard) {
            lv_keyboard_set_textarea(keyboard, ta);
            lv_obj_clear_flag(keyboard, LV_OBJ_FLAG_HIDDEN);
            // 将键盘移到最上层
            lv_obj_move_foreground(keyboard);
            
            // 如果对话框存在，将其向上移动，避免被键盘遮挡
            if (add_product_dialog) {
                lv_obj_align(add_product_dialog, LV_ALIGN_TOP_MID, 0, 30);
            }
            if (edit_product_dialog) {
                lv_obj_align(edit_product_dialog, LV_ALIGN_TOP_MID, 0, 30);
            }
        }
    }
    
    if (code == LV_EVENT_DEFOCUSED) {
        // 输入框失去焦点，隐藏键盘
        if (keyboard) {
            lv_keyboard_set_textarea(keyboard, NULL);
            lv_obj_add_flag(keyboard, LV_OBJ_FLAG_HIDDEN);
            
            // 将对话框移回原位（居中）
            if (add_product_dialog) {
                lv_obj_center(add_product_dialog);
            }
            if (edit_product_dialog) {
                lv_obj_center(edit_product_dialog);
            }
        }
    }
}


// 关闭添加商品对话框
static void close_add_dialog(lv_event_t *e) {
    ui_utils_hide_keyboard(keyboard);
    
    if (add_product_dialog) {
        lv_obj_del(add_product_dialog);
        add_product_dialog = NULL;
        add_name_ta = NULL;
        add_price_ta = NULL;
        add_stock_ta = NULL;
    }
}

// 关闭编辑商品对话框
static void close_edit_dialog(lv_event_t *e) {
    ui_utils_hide_keyboard(keyboard);
    
    if (edit_product_dialog) {
        lv_obj_del(edit_product_dialog);
        edit_product_dialog = NULL;
        edit_price_ta = NULL;
        edit_stock_ta = NULL;
        editing_product_id = -1;
    }
}

// 添加商品确认
static void add_product_confirm(lv_event_t *e) {
    if (!add_name_ta || !add_price_ta || !add_stock_ta) {
        return;
    }
    
    const char *name = lv_textarea_get_text(add_name_ta);
    const char *price_str = lv_textarea_get_text(add_price_ta);
    const char *stock_str = lv_textarea_get_text(add_stock_ta);
    
    float price = atof(price_str);
    int stock = atoi(stock_str);
    
    if (strlen(name) > 0 && price > 0 && stock >= 0) {
        ui_utils_hide_keyboard(keyboard);
        data_add_product(name, price, stock);
        ui_admin_refresh();
        close_add_dialog(e);
    }
}

// 编辑商品确认
static void edit_product_confirm(lv_event_t *e) {
    if (!edit_price_ta || !edit_stock_ta) {
        return;
    }
    
    const char *price_str = lv_textarea_get_text(edit_price_ta);
    const char *stock_str = lv_textarea_get_text(edit_stock_ta);
    
    float price = atof(price_str);
    int stock = atoi(stock_str);
    
    if (price > 0 && stock >= 0 && editing_product_id > 0) {
        ui_utils_hide_keyboard(keyboard);
        data_update_product(editing_product_id, price, stock);
        ui_admin_refresh();
        close_edit_dialog(e);
    }
}

// 创建添加商品对话框
static void show_add_product_dialog(void) {
    if (add_product_dialog) {
        return;
    }
    
    add_product_dialog = lv_obj_create(admin_screen);
    lv_obj_set_size(add_product_dialog, 400, 350);
    lv_obj_center(add_product_dialog);
    lv_obj_set_style_bg_color(add_product_dialog, lv_color_white(), 0);
    // lv_obj_set_style_border_width(add_product_dialog, 2, 0);
    lv_obj_set_height(add_product_dialog, 300);
    
    
    // 标题
    ui_utils_create_label(add_product_dialog, "添加商品", simkai_font_18, LV_ALIGN_TOP_MID, 0, 20);
    
    // 商品名称
    ui_utils_create_label(add_product_dialog, "商品名称:", simkai_font_14, LV_ALIGN_TOP_LEFT, 20, 60);
    
    add_name_ta = ui_utils_create_textarea(add_product_dialog, 360, 35, LV_ALIGN_TOP_MID, 0, 90,
                                           simkai_font_14, "请输入商品名称", 63, true, false,
                                           NULL, ta_event_cb);
    
    // 价格
    ui_utils_create_label(add_product_dialog, "价格:", simkai_font_14, LV_ALIGN_TOP_LEFT, 20, 140);
    
    add_price_ta = ui_utils_create_textarea(add_product_dialog, 360, 35, LV_ALIGN_TOP_MID, 0, 170,
                                           simkai_font_14, NULL, 10, true, false,
                                           "0123456789.", ta_event_cb);
    
    // 库存
    ui_utils_create_label(add_product_dialog, "库存:", simkai_font_14, LV_ALIGN_TOP_LEFT, 20, 220);
    
    add_stock_ta = ui_utils_create_textarea(add_product_dialog, 360, 35, LV_ALIGN_TOP_MID, 0, 250,
                                           simkai_font_14, NULL, 10, true, false,
                                           "0123456789", ta_event_cb);
    
    // 确认按钮
    ui_utils_create_button(add_product_dialog, "确认", simkai_font_14, 100, 35,
                          LV_ALIGN_BOTTOM_LEFT, 60, 80,
                          lv_color_hex(0x4CAF50), lv_color_white(),
                          add_product_confirm, NULL);
    
    // 取消按钮
    ui_utils_create_button(add_product_dialog, "取消", simkai_font_14, 100, 35,
                          LV_ALIGN_BOTTOM_RIGHT, -60, 80,
                          lv_color_hex(0x9E9E9E), lv_color_white(),
                          close_add_dialog, NULL);
}

// 创建编辑商品对话框
static void show_edit_product_dialog(int product_id) {
    if (edit_product_dialog) {
        return;
    }
    
    Product *p = data_get_product(product_id);
    if (!p) {
        return;
    }
    
    editing_product_id = product_id;
    
    edit_product_dialog = lv_obj_create(admin_screen);
    lv_obj_set_size(edit_product_dialog, 400, 350);
    lv_obj_center(edit_product_dialog);
    lv_obj_set_style_bg_color(edit_product_dialog, lv_color_white(), 0);
    lv_obj_set_style_border_width(edit_product_dialog, 2, 0);
    
    // 标题
    ui_utils_create_label(edit_product_dialog, "修改商品", simkai_font_18, LV_ALIGN_TOP_MID, 0, 20);
    
    // 商品名称（只读）
    ui_utils_create_label(edit_product_dialog, "商品名称:", simkai_font_14, LV_ALIGN_TOP_LEFT, 20, 60);
    
    ui_utils_create_label(edit_product_dialog, p->name, simkai_font_14, LV_ALIGN_TOP_MID, 0, 90);
    
    // 价格
    ui_utils_create_label(edit_product_dialog, "价格:", simkai_font_14, LV_ALIGN_TOP_LEFT, 20, 140);
    
    edit_price_ta = ui_utils_create_textarea(edit_product_dialog, 360, 35, LV_ALIGN_TOP_MID, 0, 170,
                                             simkai_font_14, NULL, 10, true, false,
                                             "0123456789.", ta_event_cb);
    char price_buf[32];
    snprintf(price_buf, sizeof(price_buf), "%.2f", p->price);
    lv_textarea_set_text(edit_price_ta, price_buf);
    
    // 库存
    ui_utils_create_label(edit_product_dialog, "库存:", simkai_font_14, LV_ALIGN_TOP_LEFT, 20, 220);
    
    edit_stock_ta = ui_utils_create_textarea(edit_product_dialog, 360, 35, LV_ALIGN_TOP_MID, 0, 250,
                                             simkai_font_14, NULL, 10, true, false,
                                             "0123456789", ta_event_cb);
    char stock_buf[32];
    snprintf(stock_buf, sizeof(stock_buf), "%d", p->stock);
    lv_textarea_set_text(edit_stock_ta, stock_buf);
    


    // 确认按钮
    ui_utils_create_button(edit_product_dialog, "确认", simkai_font_14, 100, 35,
                          LV_ALIGN_BOTTOM_LEFT, 60, 80,
                          lv_color_hex(0x4CAF50), lv_color_white(),
                          edit_product_confirm, NULL);
    
    // 取消按钮
    ui_utils_create_button(edit_product_dialog, "取消", simkai_font_14, 100, 35,
                          LV_ALIGN_BOTTOM_RIGHT, -60, 80,
                          lv_color_hex(0x9E9E9E), lv_color_white(),
                          close_edit_dialog, NULL);
}

// 删除商品按钮事件
static void delete_btn_event_handler(lv_event_t *e) {
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_CLICKED) {
        ProductRow *row = (ProductRow *)lv_event_get_user_data(e);
        data_delete_product(row->product_id);
        ui_admin_refresh();
    }
}

// 编辑商品按钮事件
static void edit_btn_event_handler(lv_event_t *e) {
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_CLICKED) {
        ProductRow *row = (ProductRow *)lv_event_get_user_data(e);
        show_edit_product_dialog(row->product_id);
    }
}

// 添加商品按钮事件
static void add_btn_event_handler(lv_event_t *e) {
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_CLICKED) {
        show_add_product_dialog();
    }
}

// 返回前台按钮事件（需要外部定义回调）
static void (*back_to_main_cb)(void) = NULL;

// 设置返回前台回调
void ui_admin_set_back_callback(void (*callback)(void)) {
    back_to_main_cb = callback;
}

static void back_btn_event_handler(lv_event_t *e) {
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_CLICKED && back_to_main_cb) {
        back_to_main_cb();
    }
}

// Swiper 滚动结束事件（页面切换）
static void swiper_scroll_end_cb(lv_event_t *e) {
    lv_obj_t *swiper = lv_event_get_target(e);
    lv_coord_t scroll_x = lv_obj_get_scroll_x(swiper);
    
    // 根据滚动位置判断当前页面
    // 每个页面宽度 800px，由于使用 LV_SCROLL_SNAP_START，对齐后应该是 0, 800, 1600
    PageType new_page;
    if (scroll_x < 400) {
        // 第一页：商品管理 (scroll_x = 0)
        new_page = PAGE_PRODUCTS;
        if (title_label) {
            lv_label_set_text(title_label, "商品管理");
        }
    } else if (scroll_x < 1200) {
        // 第二页：用户管理 (scroll_x = 800)
        new_page = PAGE_USERS;
        if (title_label) {
            lv_label_set_text(title_label, "用户管理");
        }
    } else {
        // 第三页：销售记录 (scroll_x = 1600)
        new_page = PAGE_SALES;
        if (title_label) {
            lv_label_set_text(title_label, "销售记录");
        }
    }
    
    // 只在页面切换时刷新数据，避免重复刷新
    if (new_page != current_page) {
        current_page = new_page;
        if (current_page == PAGE_USERS) {
            refresh_users_page();
        } else if (current_page == PAGE_SALES) {
            refresh_sales_page();
        }
    }
}

// 创建用户列表项
static void create_user_row(int index, User *user, int y, lv_obj_t *container) {
    if (index >= user_row_count) {
        return;
    }
    
    UserRow *row = &user_rows[index];
    
    // 创建行容器
    row->row = ui_utils_create_row_container(container, 760, 50, 20, y);
    
    // 用户名
    row->username_label = lv_label_create(row->row);
    lv_label_set_text(row->username_label, user->username);
    if (simkai_font_14) {
        lv_obj_set_style_text_font(row->username_label, simkai_font_14, 0);
    }
    lv_obj_set_pos(row->username_label, 10, 10);
    lv_obj_set_width(row->username_label, 300);
    
    // 密码（显示为星号）
    char password_mask[32];
    int len = strlen(user->password);
    memset(password_mask, '*', len);
    password_mask[len] = '\0';
    
    row->password_label = lv_label_create(row->row);
    lv_label_set_text(row->password_label, password_mask);
    if (simkai_font_14) {
        lv_obj_set_style_text_font(row->password_label, simkai_font_14, 0);
    }
    lv_obj_set_pos(row->password_label, 350, 10);
    lv_obj_set_width(row->password_label, 300);
}

// 创建销售记录列表项
static void create_sale_row(int index, SaleRecord *sale, int y, lv_obj_t *container) {
    if (index >= sale_row_count) {
        return;
    }
    
    SaleRow *row = &sale_rows[index];
    
    // 创建行容器
    row->row = ui_utils_create_row_container(container, 760, 50, 20, y);
    
    // ID
    char id_buf[16];
    snprintf(id_buf, sizeof(id_buf), "%d", sale->id);
    row->id_label = lv_label_create(row->row);
    lv_label_set_text(row->id_label, id_buf);
    if (simkai_font_12) {
        lv_obj_set_style_text_font(row->id_label, simkai_font_12, 0);
    }
    lv_obj_set_pos(row->id_label, 10, 10);
    lv_obj_set_width(row->id_label, 50);
    
    // 商品名称
    row->product_label = lv_label_create(row->row);
    lv_label_set_text(row->product_label, sale->product_name);
    if (simkai_font_12) {
        lv_obj_set_style_text_font(row->product_label, simkai_font_12, 0);
    }
    lv_obj_set_pos(row->product_label, 70, 10);
    lv_obj_set_width(row->product_label, 150);
    
    // 数量
    char qty_buf[16];
    snprintf(qty_buf, sizeof(qty_buf), "%d", sale->quantity);
    row->quantity_label = lv_label_create(row->row);
    lv_label_set_text(row->quantity_label, qty_buf);
    if (simkai_font_12) {
        lv_obj_set_style_text_font(row->quantity_label, simkai_font_12, 0);
    }
    lv_obj_set_pos(row->quantity_label, 230, 10);
    lv_obj_set_width(row->quantity_label, 50);
    
    // 单价
    char price_buf[32];
    snprintf(price_buf, sizeof(price_buf), "%.2f", sale->price);
    row->price_label = lv_label_create(row->row);
    lv_label_set_text(row->price_label, price_buf);
    if (simkai_font_12) {
        lv_obj_set_style_text_font(row->price_label, simkai_font_12, 0);
    }
    lv_obj_set_pos(row->price_label, 290, 10);
    lv_obj_set_width(row->price_label, 70);
    
    // 总价
    char total_buf[32];
    snprintf(total_buf, sizeof(total_buf), "%.2f", sale->total);
    row->total_label = lv_label_create(row->row);
    lv_label_set_text(row->total_label, total_buf);
    if (simkai_font_12) {
        lv_obj_set_style_text_font(row->total_label, simkai_font_12, 0);
    }
    lv_obj_set_style_text_color(row->total_label, lv_color_hex(0xFF0000), 0);
    lv_obj_set_pos(row->total_label, 370, 10);
    lv_obj_set_width(row->total_label, 80);
    
    // 时间
    row->time_label = lv_label_create(row->row);
    lv_label_set_text(row->time_label, sale->time);
    if (simkai_font_12) {
        lv_obj_set_style_text_font(row->time_label, simkai_font_12, 0);
    }
    lv_obj_set_pos(row->time_label, 460, 10);
    lv_obj_set_width(row->time_label, 280);
}

// 刷新用户页面
static void refresh_users_page(void) {
    if (!page_users) {
        return;
    }
    
    // 销毁旧的用户行
    if (user_rows) {
        for (int i = 0; i < user_row_count; i++) {
            if (user_rows[i].row) {
                lv_obj_del(user_rows[i].row);
            }
        }
        free(user_rows);
        user_rows = NULL;
        user_row_count = 0;
    }
    
    // 读取用户数据
    User users[MAX_USERS];
    int count = csv_read_users(users, MAX_USERS);
    if (count == 0) {
        return;
    }
    
    // 分配内存
    user_rows = (UserRow *)malloc(sizeof(UserRow) * count);
    if (!user_rows) {
        return;
    }
    memset(user_rows, 0, sizeof(UserRow) * count);
    user_row_count = count;
    
    // 获取滚动容器（用户页面的第一个子对象是表头，第二个是滚动容器）
    lv_obj_t *scroll = lv_obj_get_child(page_users, 1);
    
    // 创建用户行
    int row_height = 55;
    for (int i = 0; i < count; i++) {
        int y = i * row_height + 10;
        create_user_row(i, &users[i], y, scroll);
    }
}

// 刷新销售记录页面
static void refresh_sales_page(void) {
    if (!page_sales) {
        return;
    }
    
    // 销毁旧的销售记录行
    if (sale_rows) {
        for (int i = 0; i < sale_row_count; i++) {
            if (sale_rows[i].row) {
                lv_obj_del(sale_rows[i].row);
            }
        }
        free(sale_rows);
        sale_rows = NULL;
        sale_row_count = 0;
    }
    
    // 读取销售记录数据
    SaleRecord sales[MAX_SALES];
    int count = csv_read_sales(sales, MAX_SALES);
    if (count == 0) {
        return;
    }
    
    // 分配内存
    sale_rows = (SaleRow *)malloc(sizeof(SaleRow) * count);
    if (!sale_rows) {
        return;
    }
    memset(sale_rows, 0, sizeof(SaleRow) * count);
    sale_row_count = count;
    
    // 获取滚动容器（销售记录页面的第一个子对象是表头，第二个是滚动容器）
    lv_obj_t *scroll = lv_obj_get_child(page_sales, 1);
    
    // 创建销售记录行（从最新到最旧）
    int row_height = 55;
    for (int i = 0; i < count; i++) {
        int y = i * row_height + 10;
        // 倒序显示，最新的在前面
        create_sale_row(i, &sales[count - 1 - i], y, scroll);
    }
}

// 创建商品列表项
static void create_product_row(int index, Product *product, int y) {
    ProductRow *row = &product_rows[index];
    row->product_id = product->id;
    
    // 创建行容器
    row->row = ui_utils_create_row_container(scroll_container, 760, 50, 20, y);
    
    // ID
    char id_buf[16];
    snprintf(id_buf, sizeof(id_buf), "%d", product->id);
    row->id_label = lv_label_create(row->row);
    lv_label_set_text(row->id_label, id_buf);
    if (simkai_font_14) {
        lv_obj_set_style_text_font(row->id_label, simkai_font_14, 0);
    }
    lv_obj_set_pos(row->id_label, 10, 10);
    
    // 名称
    row->name_label = lv_label_create(row->row);
    lv_label_set_text(row->name_label, product->name);
    if (simkai_font_14) {
        lv_obj_set_style_text_font(row->name_label, simkai_font_14, 0);
    }
    lv_obj_set_pos(row->name_label, 80, 10);
    lv_obj_set_width(row->name_label, 200);
    
    // 价格
    char price_buf[32];
    snprintf(price_buf, sizeof(price_buf), "%.2f", product->price);
    row->price_label = lv_label_create(row->row);
    lv_label_set_text(row->price_label, price_buf);
    if (simkai_font_14) {
        lv_obj_set_style_text_font(row->price_label, simkai_font_14, 0);
    }
    lv_obj_set_style_text_color(row->price_label, lv_color_hex(0xFF0000), 0);
    lv_obj_set_pos(row->price_label, 300, 10);
    
    // 库存
    char stock_buf[32];
    snprintf(stock_buf, sizeof(stock_buf), "%d", product->stock);
    row->stock_label = lv_label_create(row->row);
    lv_label_set_text(row->stock_label, stock_buf);
    if (simkai_font_14) {
        lv_obj_set_style_text_font(row->stock_label, simkai_font_14, 0);
    }
    lv_obj_set_pos(row->stock_label, 450, 10);
    
    // 编辑按钮
    row->edit_btn = lv_btn_create(row->row);
    lv_obj_set_size(row->edit_btn, 55, 30);
    lv_obj_set_pos(row->edit_btn, 550, 5);
    lv_obj_set_style_bg_color(row->edit_btn, lv_color_hex(0x2196F3), 0);
    lv_obj_t *edit_label = lv_label_create(row->edit_btn);
    lv_label_set_text(edit_label, "修改");
    if (simkai_font_12) {
        lv_obj_set_style_text_font(edit_label, simkai_font_12, 0);
    }
    lv_obj_set_style_text_color(edit_label, lv_color_white(), 0);
    lv_obj_center(edit_label);
    lv_obj_add_event_cb(row->edit_btn, edit_btn_event_handler, LV_EVENT_CLICKED, row);
    
    // 删除按钮
    row->delete_btn = lv_btn_create(row->row);
    lv_obj_set_size(row->delete_btn, 55, 30);
    lv_obj_set_pos(row->delete_btn, 630, 5);
    lv_obj_set_style_bg_color(row->delete_btn, lv_color_hex(0xF44336), 0);
    lv_obj_t *delete_label = lv_label_create(row->delete_btn);
    lv_label_set_text(delete_label, "删除");
    if (simkai_font_12) {
        lv_obj_set_style_text_font(delete_label, simkai_font_12, 0);
    }
    lv_obj_set_style_text_color(delete_label, lv_color_white(), 0);
    lv_obj_center(delete_label);
    lv_obj_add_event_cb(row->delete_btn, delete_btn_event_handler, LV_EVENT_CLICKED, row);

}

// 创建后台管理界面
lv_obj_t* ui_admin_create(void) {
    if (admin_screen) {
        return admin_screen;
    }
    
    // 初始化字体
    ui_fonts_init();
    
    // 创建管理屏幕
    admin_screen = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(admin_screen, lv_color_hex(0xF0F0F0), 0);
    lv_obj_set_style_border_width(admin_screen, 0, 0);
    
    // 标题栏
    lv_obj_t *title_bar = lv_obj_create(admin_screen);
    lv_obj_set_size(title_bar, 800, 60);
    lv_obj_set_pos(title_bar, 0, 0);
    lv_obj_set_style_bg_color(title_bar, lv_color_hex(0x2196F3), 0);
    lv_obj_set_style_border_width(title_bar, 0, 0);
    lv_obj_clear_flag(title_bar, LV_OBJ_FLAG_SCROLLABLE);
    
    title_label = lv_label_create(title_bar);
    lv_label_set_text(title_label, "商品管理");
    lv_obj_set_style_text_color(title_label, lv_color_white(), 0);
    if (simkai_font_20) {
        lv_obj_set_style_text_font(title_label, simkai_font_20, 0);
    }
    lv_obj_align(title_label, LV_ALIGN_LEFT_MID, 20, 0);
    
    // 创建滑动容器（Swiper）
    swiper_container = lv_obj_create(admin_screen);
    lv_obj_set_size(swiper_container, 800, 380);
    lv_obj_set_pos(swiper_container, 0, 60);
    lv_obj_set_style_bg_color(swiper_container, lv_color_hex(0xF0F0F0), 0);
    lv_obj_set_style_border_width(swiper_container, 0, 0);
    lv_obj_set_style_pad_all(swiper_container, 0, 0);
    
    // 启用水平滚动
    lv_obj_set_scroll_dir(swiper_container, LV_DIR_HOR);
    lv_obj_set_scroll_snap_x(swiper_container, LV_SCROLL_SNAP_START);
    lv_obj_add_flag(swiper_container, LV_OBJ_FLAG_SCROLL_ONE);
    lv_obj_set_scrollbar_mode(swiper_container, LV_SCROLLBAR_MODE_OFF);
    
    // 添加滚动结束事件
    lv_obj_add_event_cb(swiper_container, swiper_scroll_end_cb, LV_EVENT_SCROLL_END, NULL);
    
    // ========== 创建商品页面 ==========
    page_products = lv_obj_create(swiper_container);
    lv_obj_set_size(page_products, 800, 380);
    lv_obj_set_pos(page_products, 0, 0);
    lv_obj_set_style_bg_color(page_products, lv_color_hex(0xF0F0F0), 0);
    lv_obj_set_style_border_width(page_products, 0, 0);
    lv_obj_clear_flag(page_products, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(page_products, LV_OBJ_FLAG_SNAPPABLE);
    
    // 商品页面表头
    lv_obj_t *header = ui_utils_create_header_container(page_products, 760, 40, 20, 10);
    
    lv_obj_t *header_id = lv_label_create(header);
    lv_label_set_text(header_id, "ID");
    if (simkai_font_14) {
        lv_obj_set_style_text_font(header_id, simkai_font_14, 0);
    }
    lv_obj_set_pos(header_id, 10, 10);
    
    lv_obj_t *header_name = lv_label_create(header);
    lv_label_set_text(header_name, "名称");
    if (simkai_font_14) {
        lv_obj_set_style_text_font(header_name, simkai_font_14, 0);
    }
    lv_obj_set_pos(header_name, 80, 10);
    
    lv_obj_t *header_price = lv_label_create(header);
    lv_label_set_text(header_price, "价格");
    if (simkai_font_14) {
        lv_obj_set_style_text_font(header_price, simkai_font_14, 0);
    }
    lv_obj_set_pos(header_price, 300, 10);
    
    lv_obj_t *header_stock = lv_label_create(header);
    lv_label_set_text(header_stock, "库存");
    if (simkai_font_14) {
        lv_obj_set_style_text_font(header_stock, simkai_font_14, 0);
    }
    lv_obj_set_pos(header_stock, 450, 10);
    
    lv_obj_t *header_action = lv_label_create(header);
    lv_label_set_text(header_action, "操作");
    if (simkai_font_14) {
        lv_obj_set_style_text_font(header_action, simkai_font_14, 0);
    }
    lv_obj_set_pos(header_action, 600, 10);
    
    // 商品页面滚动容器
    scroll_container = lv_obj_create(page_products);
    lv_obj_set_size(scroll_container, 800, 320);
    lv_obj_set_pos(scroll_container, 0, 60);
    lv_obj_set_style_bg_color(scroll_container, lv_color_hex(0xF0F0F0), 0);
    lv_obj_set_style_border_width(scroll_container, 0, 0);
    lv_obj_set_style_pad_all(scroll_container, 0, 0);
    
    // ========== 创建用户页面 ==========
    page_users = lv_obj_create(swiper_container);
    lv_obj_set_size(page_users, 800, 380);
    lv_obj_set_pos(page_users, 800, 0);
    lv_obj_set_style_bg_color(page_users, lv_color_hex(0xF0F0F0), 0);
    lv_obj_set_style_border_width(page_users, 0, 0);
    lv_obj_clear_flag(page_users, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(page_users, LV_OBJ_FLAG_SNAPPABLE);
    
    // 用户页面表头
    lv_obj_t *header_users = ui_utils_create_header_container(page_users, 760, 40, 20, 10);
    
    lv_obj_t *header_username = lv_label_create(header_users);
    lv_label_set_text(header_username, "用户名");
    if (simkai_font_14) {
        lv_obj_set_style_text_font(header_username, simkai_font_14, 0);
    }
    lv_obj_set_pos(header_username, 10, 10);
    
    lv_obj_t *header_password = lv_label_create(header_users);
    lv_label_set_text(header_password, "密码");
    if (simkai_font_14) {
        lv_obj_set_style_text_font(header_password, simkai_font_14, 0);
    }
    lv_obj_set_pos(header_password, 350, 10);
    
    // 用户页面滚动容器
    lv_obj_t *users_scroll = lv_obj_create(page_users);
    lv_obj_set_size(users_scroll, 800, 320);
    lv_obj_set_pos(users_scroll, 0, 60);
    lv_obj_set_style_bg_color(users_scroll, lv_color_hex(0xF0F0F0), 0);
    lv_obj_set_style_border_width(users_scroll, 0, 0);
    lv_obj_set_style_pad_all(users_scroll, 0, 0);
    
    // ========== 创建销售记录页面 ==========
    page_sales = lv_obj_create(swiper_container);
    lv_obj_set_size(page_sales, 800, 380);
    lv_obj_set_pos(page_sales, 1600, 0);
    lv_obj_set_style_bg_color(page_sales, lv_color_hex(0xF0F0F0), 0);
    lv_obj_set_style_border_width(page_sales, 0, 0);
    lv_obj_clear_flag(page_sales, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(page_sales, LV_OBJ_FLAG_SNAPPABLE);
    
    // 销售记录页面表头
    lv_obj_t *header_sales = ui_utils_create_header_container(page_sales, 760, 40, 20, 10);
    
    lv_obj_t *header_sale_id = lv_label_create(header_sales);
    lv_label_set_text(header_sale_id, "ID");
    if (simkai_font_12) {
        lv_obj_set_style_text_font(header_sale_id, simkai_font_12, 0);
    }
    lv_obj_set_pos(header_sale_id, 10, 10);
    
    lv_obj_t *header_sale_product = lv_label_create(header_sales);
    lv_label_set_text(header_sale_product, "商品");
    if (simkai_font_12) {
        lv_obj_set_style_text_font(header_sale_product, simkai_font_12, 0);
    }
    lv_obj_set_pos(header_sale_product, 70, 10);
    
    lv_obj_t *header_sale_qty = lv_label_create(header_sales);
    lv_label_set_text(header_sale_qty, "数量");
    if (simkai_font_12) {
        lv_obj_set_style_text_font(header_sale_qty, simkai_font_12, 0);
    }
    lv_obj_set_pos(header_sale_qty, 230, 10);
    
    lv_obj_t *header_sale_price = lv_label_create(header_sales);
    lv_label_set_text(header_sale_price, "单价");
    if (simkai_font_12) {
        lv_obj_set_style_text_font(header_sale_price, simkai_font_12, 0);
    }
    lv_obj_set_pos(header_sale_price, 290, 10);
    
    lv_obj_t *header_sale_total = lv_label_create(header_sales);
    lv_label_set_text(header_sale_total, "总价");
    if (simkai_font_12) {
        lv_obj_set_style_text_font(header_sale_total, simkai_font_12, 0);
    }
    lv_obj_set_pos(header_sale_total, 370, 10);
    
    lv_obj_t *header_sale_time = lv_label_create(header_sales);
    lv_label_set_text(header_sale_time, "时间");
    if (simkai_font_12) {
        lv_obj_set_style_text_font(header_sale_time, simkai_font_12, 0);
    }
    lv_obj_set_pos(header_sale_time, 460, 10);
    
    // 销售记录页面滚动容器
    lv_obj_t *sales_scroll = lv_obj_create(page_sales);
    lv_obj_set_size(sales_scroll, 800, 320);
    lv_obj_set_pos(sales_scroll, 0, 60);
    lv_obj_set_style_bg_color(sales_scroll, lv_color_hex(0xF0F0F0), 0);
    lv_obj_set_style_border_width(sales_scroll, 0, 0);
    lv_obj_set_style_pad_all(sales_scroll, 0, 0);
    
    // 底部操作栏
    lv_obj_t *bottom_bar = lv_obj_create(admin_screen);
    lv_obj_set_size(bottom_bar, 800, 40);
    lv_obj_set_pos(bottom_bar, 0, 440);
    lv_obj_set_style_bg_color(bottom_bar, lv_color_white(), 0);
    lv_obj_set_style_border_width(bottom_bar, 0, 0);
    lv_obj_clear_flag(bottom_bar, LV_OBJ_FLAG_SCROLLABLE);
    
    // 添加商品按钮
    lv_obj_t *add_btn = lv_btn_create(bottom_bar);
    lv_obj_set_size(add_btn, 120, 35);
    lv_obj_align(add_btn, LV_ALIGN_CENTER, 200, 0);
    lv_obj_set_style_bg_color(add_btn, lv_color_hex(0x4CAF50), 0);
    lv_obj_t *add_label = lv_label_create(add_btn);
    lv_label_set_text(add_label, "添加商品");
    if (simkai_font_16) {
        lv_obj_set_style_text_font(add_label, simkai_font_16, 0);
    }
    lv_obj_set_style_text_color(add_label, lv_color_white(), 0);
    lv_obj_center(add_label);
    lv_obj_add_event_cb(add_btn, add_btn_event_handler, LV_EVENT_CLICKED, NULL);



    // 返回前台按钮
    lv_obj_t *back_btn = lv_btn_create(bottom_bar);
    lv_obj_set_size(back_btn, 120, 35);
    lv_obj_align(back_btn, LV_ALIGN_CENTER, -200, 0);
    lv_obj_set_style_bg_color(back_btn, lv_color_hex(0x4CAF50), 0);
    lv_obj_t *back_label  = lv_label_create(back_btn);
    lv_label_set_text(back_label , "返回前台");
    if (simkai_font_16) {
        lv_obj_set_style_text_font(back_label , simkai_font_16, 0);
    }
    lv_obj_set_style_text_color(back_label , lv_color_white(), 0);
    lv_obj_center(back_label );
    lv_obj_add_event_cb(back_btn, back_btn_event_handler, LV_EVENT_CLICKED, NULL);    
    
    // 创建虚拟键盘
    keyboard = lv_keyboard_create(admin_screen);
    lv_obj_set_size(keyboard, 800, 180);
    lv_obj_align(keyboard, LV_ALIGN_BOTTOM_MID, 0, 0);
    // 初始状态隐藏键盘
    lv_obj_add_flag(keyboard, LV_OBJ_FLAG_HIDDEN);
    
    // 刷新界面（加载商品列表）
    ui_admin_refresh();
    
    return admin_screen;
}

// 刷新界面
void ui_admin_refresh(void) {
    if (!admin_screen) {
        return;
    }
    
    // 重新加载商品数据
    data_init();
    
    // 销毁旧的商品行
    if (product_rows) {
        for (int i = 0; i < row_count; i++) {
            if (product_rows[i].row) {
                lv_obj_del(product_rows[i].row);
            }
        }
        free(product_rows);
        product_rows = NULL;
        row_count = 0;
    }
    
    // 获取商品列表
    int count;
    Product *products = data_get_all_products(&count);
    if (count == 0) {
        return;
    }
    
    // 分配内存
    product_rows = (ProductRow *)malloc(sizeof(ProductRow) * count);
    if (!product_rows) {
        return;
    }
    memset(product_rows, 0, sizeof(ProductRow) * count);
    
    // 创建商品行
    int row_height = 55;
    for (int i = 0; i < count; i++) {
        int y = i * row_height + 10;
        create_product_row(i, &products[i], y);
        row_count++;
    }
}

// 销毁界面
void ui_admin_destroy(void) {
    if (add_product_dialog) {
        lv_obj_del(add_product_dialog);
        add_product_dialog = NULL;
    }
    
    if (edit_product_dialog) {
        lv_obj_del(edit_product_dialog);
        edit_product_dialog = NULL;
    }
    
    if (product_rows) {
        for (int i = 0; i < row_count; i++) {
            if (product_rows[i].row) {
                lv_obj_del(product_rows[i].row);
            }
        }
        free(product_rows);
        product_rows = NULL;
    }
    
    if (user_rows) {
        for (int i = 0; i < user_row_count; i++) {
            if (user_rows[i].row) {
                lv_obj_del(user_rows[i].row);
            }
        }
        free(user_rows);
        user_rows = NULL;
        user_row_count = 0;
    }
    
    if (sale_rows) {
        for (int i = 0; i < sale_row_count; i++) {
            if (sale_rows[i].row) {
                lv_obj_del(sale_rows[i].row);
            }
        }
        free(sale_rows);
        sale_rows = NULL;
        sale_row_count = 0;
    }
    
    if (admin_screen) {
        lv_obj_del(admin_screen);
        admin_screen = NULL;
    }
    
    scroll_container = NULL;
    swiper_container = NULL;
    page_products = NULL;
    page_users = NULL;
    page_sales = NULL;
    title_label = NULL;
    row_count = 0;
    editing_product_id = -1;
}

// 获取管理界面屏幕
lv_obj_t* ui_admin_get_screen(void) {
    return admin_screen;
}

