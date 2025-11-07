#ifndef CSV_HANDLER_H
#define CSV_HANDLER_H

#include "types.h"

// CSV文件路径
#define CSV_PRODUCTS_PATH "./data/products.csv"
#define CSV_USERS_PATH "./data/users.csv"
#define CSV_SALES_PATH "./data/sales.csv"

// 读取商品数据
int csv_read_products(Product *products, int max_count);

// 写入商品数据
int csv_write_products(Product *products, int count);

// 添加销售记录
int csv_add_sale_record(int product_id, const char *name, int qty, float price);

// 验证用户
int csv_verify_user(const char *username, const char *password);

// 读取用户列表
int csv_read_users(User *users, int max_count);

// 读取销售记录
int csv_read_sales(SaleRecord *sales, int max_count);

#endif // CSV_HANDLER_H

