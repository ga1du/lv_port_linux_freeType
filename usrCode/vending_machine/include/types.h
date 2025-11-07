#ifndef TYPES_H
#define TYPES_H

#include <stdint.h>

// 商品结构体
typedef struct {
    int id;
    char name[64];
    float price;
    int stock;
} Product;

// 用户结构体
typedef struct {
    char username[32];
    char password[32];
} User;

// 销售记录结构体
typedef struct {
    int id;
    int product_id;
    char product_name[64];
    int quantity;
    float price;
    float total;
    char time[32];
} SaleRecord;

#endif // TYPES_H

