#include "vending_machine/include/csv_handler.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// 读取商品数据
int csv_read_products(Product *products, int max_count) {
    FILE *fp = fopen(CSV_PRODUCTS_PATH, "r");
    if (!fp) {
        return 0;
    }

    char line[256];
    int count = 0;
    
    // 跳过表头
    if (fgets(line, sizeof(line), fp)) {
        // 读取数据行
        while (fgets(line, sizeof(line), fp) && count < max_count) {
            // 跳过空行
            if (strlen(line) < 3) continue;
            
            Product *p = &products[count];
            if (sscanf(line, "%d,%63[^,],%f,%d", 
                       &p->id, p->name, &p->price, &p->stock) == 4) {
                count++;
            }
        }
    }
    
    fclose(fp);
    return count;
}

// 写入商品数据
int csv_write_products(Product *products, int count) {
    FILE *fp = fopen(CSV_PRODUCTS_PATH, "w");
    if (!fp) {
        return -1;
    }

    // 写入表头
    fprintf(fp, "id,name,price,stock\n");
    
    // 写入数据
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d,%s,%.2f,%d\n", 
                products[i].id, 
                products[i].name, 
                products[i].price, 
                products[i].stock);
    }
    
    fclose(fp);
    return 0;
}

// 获取当前时间字符串
static void get_current_time(char *time_str, size_t size) {
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(time_str, size, "%Y-%m-%d %H:%M:%S", tm_info);
}

// 获取销售记录最大ID
static int get_max_sale_id(void) {
    FILE *fp = fopen(CSV_SALES_PATH, "r");
    if (!fp) {
        return 0;
    }

    char line[256];
    int max_id = 0;
    
    // 跳过表头
    if (fgets(line, sizeof(line), fp)) {
        while (fgets(line, sizeof(line), fp)) {
            int id;
            if (sscanf(line, "%d,", &id) == 1) {
                if (id > max_id) max_id = id;
            }
        }
    }
    
    fclose(fp);
    return max_id;
}

// 添加销售记录
int csv_add_sale_record(int product_id, const char *name, int qty, float price) {
    FILE *fp = fopen(CSV_SALES_PATH, "a");
    if (!fp) {
        // 如果文件不存在，创建新文件并写入表头
        fp = fopen(CSV_SALES_PATH, "w");
        if (!fp) {
            return -1;
        }
        fprintf(fp, "id,product_id,product_name,quantity,price,total,time\n");
    }
    
    int new_id = get_max_sale_id() + 1;
    float total = price * qty;
    char time_str[32];
    get_current_time(time_str, sizeof(time_str));
    
    fprintf(fp, "%d,%d,%s,%d,%.2f,%.2f,%s\n",
            new_id, product_id, name, qty, price, total, time_str);
    
    fclose(fp);
    return 0;
}

// 验证用户
int csv_verify_user(const char *username, const char *password) {
    FILE *fp = fopen(CSV_USERS_PATH, "r");
    if (!fp) {
        return 0;
    }

    char line[128];
    int found = 0;
    
    // 跳过表头
    if (fgets(line, sizeof(line), fp)) {
        while (fgets(line, sizeof(line), fp)) {
            char user[32], pass[32];
            if (sscanf(line, "%31[^,],%31[^\n]", user, pass) == 2) {
                if (strcmp(user, username) == 0 && strcmp(pass, password) == 0) {
                    found = 1;
                    break;
                }
            }
        }
    }
    
    fclose(fp);
    return found;
}

// 读取用户列表
int csv_read_users(User *users, int max_count) {
    FILE *fp = fopen(CSV_USERS_PATH, "r");
    if (!fp) {
        return 0;
    }

    char line[128];
    int count = 0;
    
    // 跳过表头
    if (fgets(line, sizeof(line), fp)) {
        while (fgets(line, sizeof(line), fp) && count < max_count) {
            // 跳过空行
            if (strlen(line) < 3) continue;
            
            User *u = &users[count];
            if (sscanf(line, "%31[^,],%31[^\n]", u->username, u->password) == 2) {
                count++;
            }
        }
    }
    
    fclose(fp);
    return count;
}

// 读取销售记录
int csv_read_sales(SaleRecord *sales, int max_count) {
    FILE *fp = fopen(CSV_SALES_PATH, "r");
    if (!fp) {
        return 0;
    }

    char line[512];
    int count = 0;
    
    // 跳过表头
    if (fgets(line, sizeof(line), fp)) {
        while (fgets(line, sizeof(line), fp) && count < max_count) {
            // 跳过空行
            if (strlen(line) < 3) continue;
            
            SaleRecord *s = &sales[count];
            // 解析：id,product_id,product_name,quantity,price,total,time
            if (sscanf(line, "%d,%d,%63[^,],%d,%f,%f,%31[^\n]", 
                      &s->id, &s->product_id, s->product_name, 
                      &s->quantity, &s->price, &s->total, s->time) == 7) {
                count++;
            }
        }
    }
    
    fclose(fp);
    return count;
}

