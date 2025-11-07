#ifndef UI_MAIN_H
#define UI_MAIN_H

#include "lvgl/lvgl.h"


// 商品卡片结构
typedef struct {
    lv_obj_t *card;           // 商品卡片容器
    lv_obj_t *name_label;     // 商品名称
    lv_obj_t *price_label;    // 价格标签
    lv_obj_t *stock_label;    // 库存标签
    lv_obj_t *qty_label;      // 数量显示
    lv_obj_t *btn_minus;      // 减按钮
    lv_obj_t *btn_plus;       // 加按钮
    int product_id;           // 商品ID
    int quantity;             // 当前选择的数量
} ProductCard;

static lv_obj_t *main_screen = NULL;
static lv_obj_t *scroll_container = NULL;
static lv_obj_t *total_label = NULL;
static lv_obj_t *purchase_btn = NULL;
static ProductCard *product_cards = NULL;
static int card_count = 0;
static float total_price = 0.0f;
static void (*admin_btn_callback)(void) = NULL;


// 创建前台主界面
lv_obj_t* ui_main_create(void);

// 刷新界面（更新商品列表和库存）
void ui_main_refresh(void);

// 销毁界面
void ui_main_destroy(void);

// 设置管理按钮回调函数
void ui_main_set_admin_callback(void (*callback)(void));

#endif // UI_MAIN_H

