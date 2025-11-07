#include "vending_machine/include/ui_main.h"
#include "vending_machine/include/data_manager.h"
#include "vending_machine/include/types.h"
#include "vending_machine/include/ui_fonts.h"
#include "vending_machine/include/ui_utils.h"
#include "lvgl/src/core/lv_indev.h"
#include "lvgl/src/misc/lv_area.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>



// 更新总价显示
static void update_total_price(void) {
    total_price = 0.0f;
    for (int i = 0; i < card_count; i++) {
        Product *p = data_get_product(product_cards[i].product_id);
        if (p && product_cards[i].quantity > 0) {
            total_price += p->price * product_cards[i].quantity;
        }
    }
    
    char buf[32];
    snprintf(buf, sizeof(buf), "总价: %.2f", total_price);
    lv_label_set_text(total_label, buf);
}

// 更新数量显示
static void update_quantity_label(ProductCard *card) {
    char buf[16];
    snprintf(buf, sizeof(buf), "%d", card->quantity);
    lv_label_set_text(card->qty_label, buf);
    update_total_price();
}

// 减数量按钮事件处理
static void minus_btn_event_handler(lv_event_t *e) {
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_CLICKED) {
        ProductCard *card = (ProductCard *)lv_event_get_user_data(e);
        if (card->quantity > 0) {
            card->quantity--;
            update_quantity_label(card);
        }
    }
}

// 手势事件处理（检测左滑进入登录界面）
static void gesture_event_handler(lv_event_t *e) {
    lv_event_code_t code = lv_event_get_code(e);
    
    if (code == LV_EVENT_GESTURE) {
        lv_indev_t *indev = lv_indev_get_act();
        if (indev) {
            lv_dir_t dir = lv_indev_get_gesture_dir(indev);
            // 检测到左滑手势
            if (dir == LV_DIR_LEFT) {
                if (admin_btn_callback) {
                    admin_btn_callback();
                }
            }
        }
    }
}

// 加数量按钮事件处理
static void plus_btn_event_handler(lv_event_t *e) {
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_CLICKED) {
        ProductCard *card = (ProductCard *)lv_event_get_user_data(e);
        Product *p = data_get_product(card->product_id);
        if (p && card->quantity < p->stock) {
            card->quantity++;
            update_quantity_label(card);
        }
    }
}

// 购买按钮事件处理
static void purchase_btn_event_handler(lv_event_t *e) {
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_CLICKED) {
        int has_purchase = 0;
        
        // 遍历所有商品卡片，处理有数量的商品
        for (int i = 0; i < card_count; i++) {
            if (product_cards[i].quantity > 0) {
                int result = data_purchase_product(product_cards[i].product_id, 
                                                   product_cards[i].quantity);
                if (result == 0) {
                    has_purchase = 1;
                    product_cards[i].quantity = 0;
                    update_quantity_label(&product_cards[i]);
                }
            }
        }
        
        if (has_purchase) {
            // 刷新界面显示最新库存
            ui_main_refresh();
        }
    }
}

// 创建商品卡片
static void create_product_card(int index, Product *product, int x, int y, int width, int height) {
    ProductCard *card = &product_cards[index];
    card->product_id = product->id;
    card->quantity = 0;
    
    // 创建卡片容器
    card->card = lv_obj_create(scroll_container);
    lv_obj_set_size(card->card, width, height);
    lv_obj_set_pos(card->card, x, y);
    lv_obj_set_style_pad_all(card->card, 10, 0);
    lv_obj_set_style_border_width(card->card, 2, 0);
    lv_obj_set_style_border_color(card->card, lv_color_hex(0xCCCCCC), 0);
    lv_obj_set_style_radius(card->card, 5, 0);
    
    // 商品名称
    card->name_label = lv_label_create(card->card);
    lv_label_set_text(card->name_label, product->name);
    if (simkai_font_16) {
        lv_obj_set_style_text_font(card->name_label, simkai_font_16, 0);
    }
    lv_obj_align(card->name_label, LV_ALIGN_TOP_MID, 0, 5);
    
    // 价格
    char price_buf[32];
    snprintf(price_buf, sizeof(price_buf), "%.2f", product->price);
    card->price_label = lv_label_create(card->card);
    lv_label_set_text(card->price_label, price_buf);
    lv_obj_set_style_text_color(card->price_label, lv_color_hex(0xFF0000), 0);
    if (simkai_font_14) {
        lv_obj_set_style_text_font(card->price_label, simkai_font_14, 0);
    }
    lv_obj_align(card->price_label, LV_ALIGN_TOP_MID, 0, 30);
    
    // 库存
    char stock_buf[32];
    snprintf(stock_buf, sizeof(stock_buf), "库存:%d", product->stock);
    card->stock_label = lv_label_create(card->card);
    lv_label_set_text(card->stock_label, stock_buf);
    if (simkai_font_12) {
        lv_obj_set_style_text_font(card->stock_label, simkai_font_12, 0);
    }
    lv_obj_align(card->stock_label, LV_ALIGN_TOP_MID, 0, 50);
    
    // 数量选择区域
    int btn_size = 30;
    
    // 减按钮
    card->btn_minus = lv_btn_create(card->card);
    lv_obj_set_size(card->btn_minus, btn_size, btn_size);
    lv_obj_align(card->btn_minus, LV_ALIGN_BOTTOM_LEFT, 10, -5);
    lv_obj_t *minus_label = lv_label_create(card->btn_minus);
    lv_label_set_text(minus_label, "-");
    lv_obj_center(minus_label);
    lv_obj_add_event_cb(card->btn_minus, minus_btn_event_handler, LV_EVENT_CLICKED, card);
    
    // 数量显示
    card->qty_label = lv_label_create(card->card);
    lv_label_set_text(card->qty_label, "0");
    if (simkai_font_16) {
        lv_obj_set_style_text_font(card->qty_label, simkai_font_16, 0);
    }
    lv_obj_align(card->qty_label, LV_ALIGN_BOTTOM_MID, 0, -10);
    
    // 加按钮
    card->btn_plus = lv_btn_create(card->card);
    lv_obj_set_size(card->btn_plus, btn_size, btn_size);
    lv_obj_align(card->btn_plus, LV_ALIGN_BOTTOM_RIGHT, -10, -5);
    lv_obj_t *plus_label = lv_label_create(card->btn_plus);
    lv_label_set_text(plus_label, "+");
    lv_obj_center(plus_label);
    lv_obj_add_event_cb(card->btn_plus, plus_btn_event_handler, LV_EVENT_CLICKED, card);
}

// 创建前台主界面
lv_obj_t* ui_main_create(void) {
    // 如果界面已存在，确保回调被设置后直接返回
    if (main_screen) {
        // 如果回调已设置，确保它仍然有效
        if (admin_btn_callback) {
            printf("界面已存在\n");
        }
        return main_screen;
    }
    
    // 初始化 SimKai 字体
    ui_fonts_init();
    
    // 创建主屏幕
    main_screen = lv_obj_create(NULL);
    lv_scr_load(main_screen);
    lv_obj_set_style_bg_color(main_screen, lv_color_hex(0xF0F0F0), 0);
    // 禁用主屏幕的滚动，确保手势事件能正确触发
    lv_obj_clear_flag(main_screen, LV_OBJ_FLAG_SCROLLABLE);
    
    // 标题栏
    lv_obj_t *title_bar = lv_obj_create(main_screen);
    lv_obj_set_size(title_bar, 800, 70);
    lv_obj_set_pos(title_bar, 0, 0);
    lv_obj_set_style_bg_color(title_bar, lv_color_hex(0x2196F3), 0);
    lv_obj_set_style_border_width(title_bar, 0, 0);
    lv_obj_clear_flag(title_bar, LV_OBJ_FLAG_SCROLLABLE);
    
    // 创建标题标签
    lv_obj_t *title_label = lv_label_create(title_bar);
    lv_label_set_text(title_label, "自动售货机");
    lv_obj_set_style_text_color(title_label, lv_color_white(), 0);
    if (simkai_font_20) {
        lv_obj_set_style_text_font(title_label, simkai_font_20, 0);
    }
    lv_obj_align(title_label, LV_ALIGN_CENTER, 0, 0);
    // 确保标题标签不阻挡手势事件
    lv_obj_clear_flag(title_label, LV_OBJ_FLAG_CLICKABLE);
    
    // 在主屏幕上绑定手势事件处理（左滑进入登录界面）
    lv_obj_add_event_cb(main_screen, gesture_event_handler, LV_EVENT_GESTURE, NULL);
    printf("手势事件已绑定，左滑可进入登录界面\n");
    
    // 滚动容器（商品列表区域）
    scroll_container = lv_obj_create(main_screen);
    lv_obj_set_size(scroll_container, 800, 340);
    lv_obj_set_pos(scroll_container, 0, 60);
    lv_obj_set_style_bg_color(scroll_container, lv_color_hex(0xF0F0F0), 0);
    lv_obj_set_style_border_width(scroll_container, 0, 0);
    lv_obj_set_style_pad_all(scroll_container, 0, 0);
    // 禁用水平滚动，只允许垂直滚动，这样左滑手势可以传递到主屏幕
    lv_obj_set_scroll_dir(scroll_container, LV_DIR_VER);
    // 允许手势事件向上传递到父对象（主屏幕）
    lv_obj_add_flag(scroll_container, LV_OBJ_FLAG_GESTURE_BUBBLE);
    
    // 底部操作栏
    lv_obj_t *bottom_bar = lv_obj_create(main_screen);
    lv_obj_set_size(bottom_bar, 800, 80);
    lv_obj_set_pos(bottom_bar, 0, 400);
    lv_obj_set_style_bg_color(bottom_bar, lv_color_white(), 0);
    lv_obj_set_style_border_width(bottom_bar, 0, 0);
    lv_obj_clear_flag(bottom_bar, LV_OBJ_FLAG_SCROLLABLE);
    
    // 总价标签
    total_label = lv_label_create(bottom_bar);
    lv_label_set_text(total_label, "总价: 0.00");
    if (simkai_font_18) {
        lv_obj_set_style_text_font(total_label, simkai_font_18, 0);
    }
    lv_obj_align(total_label, LV_ALIGN_LEFT_MID, 30, 0);
    
    // 购买按钮
    purchase_btn = lv_btn_create(bottom_bar);
    lv_obj_set_size(purchase_btn, 150, 50);
    lv_obj_align(purchase_btn, LV_ALIGN_RIGHT_MID, -30, 0);
    lv_obj_set_style_bg_color(purchase_btn, lv_color_hex(0x4CAF50), 0);
    lv_obj_t *btn_label = lv_label_create(purchase_btn);
    lv_label_set_text(btn_label, "购买");
    if (simkai_font_18) {
        lv_obj_set_style_text_font(btn_label, simkai_font_18, 0);
    }
    lv_obj_set_style_text_color(btn_label, lv_color_white(), 0);
    lv_obj_center(btn_label);
    lv_obj_add_event_cb(purchase_btn, purchase_btn_event_handler, LV_EVENT_CLICKED, NULL);
    
    // 刷新界面（加载商品）
    ui_main_refresh();
    
    return main_screen;
}

// 刷新界面
void ui_main_refresh(void) {
    if (!main_screen) {
        return;
    }
    
    // 重新加载商品数据（获取最新库存信息）
    data_init();
    
    // 销毁旧的商品卡片
    if (product_cards) {
        for (int i = 0; i < card_count; i++) {
            if (product_cards[i].card) {
                lv_obj_del(product_cards[i].card);
            }
        }
        free(product_cards);
        product_cards = NULL;
        card_count = 0;
    }
    
    // 获取商品列表
    int count;
    Product *products = data_get_all_products(&count);
    if (count == 0) {
        return;
    }
    
    // 分配商品卡片内存
    product_cards = (ProductCard *)malloc(sizeof(ProductCard) * count);
    if (!product_cards) {
        return;
    }
    memset(product_cards, 0, sizeof(ProductCard) * count);
    
    // 创建商品卡片（3列布局）
    int card_width = 240;
    int card_height = 150;
    int padding = 10;
    int cols = 3;
    
    for (int i = 0; i < count; i++) {
        int row = i / cols;
        int col = i % cols;
        int x = col * (card_width + padding) + padding;
        int y = row * (card_height + padding) + padding;
        
        create_product_card(i, &products[i], x, y, card_width, card_height);
        card_count++;
    }
    
    // 滚动容器高度保持为340，内容超出时自动滚动
    // LVGL会自动处理滚动，当子对象超出容器边界时
    
    // 重置总价
    total_price = 0.0f;
    update_total_price();
}

// 销毁界面
void ui_main_destroy(void) {
    if (product_cards) {
        for (int i = 0; i < card_count; i++) {
            if (product_cards[i].card) {
                lv_obj_del(product_cards[i].card);
            }
        }
        free(product_cards);
        product_cards = NULL;
    }
    
    if (main_screen) {
        lv_obj_del(main_screen);
        main_screen = NULL;
    }
    
    scroll_container = NULL;
    total_label = NULL;
    purchase_btn = NULL;
    card_count = 0;
    total_price = 0.0f;
    admin_btn_callback = NULL;
}

// 设置管理按钮回调函数
void ui_main_set_admin_callback(void (*callback)(void)) {
    admin_btn_callback = callback;
    if (admin_btn_callback) {
        printf("ui_main_set_admin_callback: 回调函数成功\n");
    } else {
        printf("ui_main_set_admin_callback: 回调函数失败\n");
    }
}
