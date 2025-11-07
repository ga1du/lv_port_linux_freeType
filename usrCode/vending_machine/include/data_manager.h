#ifndef DATA_MANAGER_H
#define DATA_MANAGER_H

#include "types.h"

#define MAX_PRODUCTS 100

// 初始化数据管理器
int data_init(void);

// 添加商品
int data_add_product(const char *name, float price, int stock);

// 删除商品
int data_delete_product(int id);

// 更新商品
int data_update_product(int id, float price, int stock);

// 获取商品
Product* data_get_product(int id);

// 获取所有商品
Product* data_get_all_products(int *count);

// 购买商品
int data_purchase_product(int id, int quantity);

// 保存所有数据
void data_save_all(void);

#endif // DATA_MANAGER_H

