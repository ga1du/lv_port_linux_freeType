#include "vending_machine/include/data_manager.h"
#include "vending_machine/include/csv_handler.h"
#include <string.h>

static Product products[MAX_PRODUCTS];
static int product_count = 0;

// 初始化数据管理器
int data_init(void) {
    product_count = csv_read_products(products, MAX_PRODUCTS);
    return (product_count >= 0) ? 0 : -1;
}

// 添加商品
int data_add_product(const char *name, float price, int stock) {
    if (product_count >= MAX_PRODUCTS) {
        return -1;
    }
    
    Product *p = &products[product_count];
    p->id = (product_count == 0) ? 1 : products[product_count - 1].id + 1;
    strncpy(p->name, name, sizeof(p->name) - 1);
    p->name[sizeof(p->name) - 1] = '\0';
    p->price = price;
    p->stock = stock;
    
    product_count++;
    data_save_all();
    return p->id;
}

// 删除商品
int data_delete_product(int id) {
    for (int i = 0; i < product_count; i++) {
        if (products[i].id == id) {
            // 移动后续元素
            for (int j = i; j < product_count - 1; j++) {
                products[j] = products[j + 1];
            }
            product_count--;
            data_save_all();
            return 0;
        }
    }
    return -1;
}

// 更新商品
int data_update_product(int id, float price, int stock) {
    for (int i = 0; i < product_count; i++) {
        if (products[i].id == id) {
            products[i].price = price;
            products[i].stock = stock;
            data_save_all();
            return 0;
        }
    }
    return -1;
}

// 获取商品
Product* data_get_product(int id) {
    for (int i = 0; i < product_count; i++) {
        if (products[i].id == id) {
            return &products[i];
        }
    }
    return NULL;
}

// 获取所有商品
Product* data_get_all_products(int *count) {
    if (count) {
        *count = product_count;
    }
    return products;
}

// 购买商品
int data_purchase_product(int id, int quantity) {
    Product *p = data_get_product(id);
    if (!p) {
        return -1; // 商品不存在
    }
    
    if (p->stock < quantity) {
        return -2; // 库存不足
    }
    
    // 扣减库存
    p->stock -= quantity;
    
    // 保存销售记录
    csv_add_sale_record(id, p->name, quantity, p->price);
    
    // 保存商品数据
    data_save_all();
    
    return 0; // 成功
}

// 保存所有数据
void data_save_all(void) {
    csv_write_products(products, product_count);
}

