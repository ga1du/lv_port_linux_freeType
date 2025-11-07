#ifndef UI_ADMIN_H
#define UI_ADMIN_H

#include "lvgl/lvgl.h"

// 页面类型枚举
typedef enum {
    PAGE_PRODUCTS = 0,  // 商品页面
    PAGE_USERS = 1,     // 用户页面
    PAGE_SALES = 2      // 销售记录页面
} PageType;

// 商品列表项结构
typedef struct {
    lv_obj_t *row;
    lv_obj_t *id_label;
    lv_obj_t *name_label;
    lv_obj_t *price_label;
    lv_obj_t *stock_label;
    lv_obj_t *delete_btn;
    lv_obj_t *edit_btn;
    int product_id;
} ProductRow;

// 用户行结构
typedef struct {
    lv_obj_t *row;
    lv_obj_t *username_label;
    lv_obj_t *password_label;
} UserRow;

// 销售记录行结构
typedef struct {
    lv_obj_t *row;
    lv_obj_t *id_label;
    lv_obj_t *product_label;
    lv_obj_t *quantity_label;
    lv_obj_t *price_label;
    lv_obj_t *total_label;
    lv_obj_t *time_label;
} SaleRow;

// 静态变量定义
static lv_obj_t *admin_screen = NULL;
static lv_obj_t *scroll_container = NULL;
static ProductRow *product_rows = NULL;
static int row_count = 0;
static lv_obj_t *add_product_dialog = NULL;
static lv_obj_t *add_name_ta = NULL;
static lv_obj_t *add_price_ta = NULL;
static lv_obj_t *add_stock_ta = NULL;
static lv_obj_t *edit_product_dialog = NULL;
static lv_obj_t *edit_price_ta = NULL;
static lv_obj_t *edit_stock_ta = NULL;
static lv_obj_t *keyboard = NULL;
static int editing_product_id = -1;

// 页面容器
static lv_obj_t *swiper_container = NULL;  // 滑动容器
static lv_obj_t *page_products = NULL;     // 商品页面
static lv_obj_t *page_users = NULL;        // 用户页面
static lv_obj_t *page_sales = NULL;       // 销售记录页面
static lv_obj_t *title_label = NULL;       // 标题标签
static PageType current_page = PAGE_PRODUCTS;

// 用户和销售记录的行数据
static UserRow *user_rows = NULL;
static int user_row_count = 0;
static SaleRow *sale_rows = NULL;
static int sale_row_count = 0;



#define MAX_USERS 100
#define MAX_SALES 1000



// 创建后台管理界面
lv_obj_t* ui_admin_create(void);

// 刷新界面（更新商品列表）
void ui_admin_refresh(void);

// 销毁界面
void ui_admin_destroy(void);

// 获取管理界面的屏幕对象
lv_obj_t* ui_admin_get_screen(void);

// 设置返回前台的回调函数
void ui_admin_set_back_callback(void (*callback)(void));

#endif // UI_ADMIN_H

