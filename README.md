# LVGL for frame buffer device
# LVGL简易自动售货机展示机项目计划书

## 项目概述

**项目名称**: LVGL简易自动售货机展示机  
**开发目标**: 实现一个简易的自动售货机展示系统  
**显示分辨率**: 800x480  
**数据存储**: CSV文件格式  

## 功能需求

### 1. 前台展示功能
- **商品列表显示**: 以网格形式展示商品（名称、价格、库存）
- **数量选择**: 每个商品提供数量增减按钮（+/-）
- **总价计算**: 实时显示选中商品的总价
- **购买功能**: 点击购买按钮完成交易，自动扣减库存并保存销售记录

### 2. 后台管理功能
- **管理员登录**: 固定账号密码验证（用户名：admin，密码：admin123）
- **商品管理**: 
  - 查看商品列表
  - 添加新商品（名称、价格、库存）
  - 删除商品
  - 修改商品信息（价格、库存）

### 3. 数据存储
- **商品数据**: `data/products.csv` - 存储商品ID、名称、价格、库存
- **用户数据**: `data/users.csv` - 存储管理员账号密码
- **销售记录**: `data/sales.csv` - 存储销售记录（商品ID、名称、数量、价格、总价、时间）

## 项目结构

```
usrCode/vending_machine/
├── include/
│   ├── vending_machine_app.h    # 主应用头文件
│   ├── ui_main.h                # 前台界面
│   ├── ui_admin.h               # 后台管理界面
│   ├── ui_login.h               # 登录界面
│   ├── csv_handler.h            # CSV文件处理
│   ├── data_manager.h           # 数据管理
│   └── types.h                  # 数据类型定义
├── src/
│   ├── vending_machine_app.c    # 主应用逻辑
│   ├── ui_main.c                # 前台界面实现
│   ├── ui_admin.c               # 后台界面实现
│   ├── ui_login.c               # 登录界面实现
│   ├── csv_handler.c            # CSV文件读写
│   └── data_manager.c           # 数据管理逻辑

data/                             # CSV数据目录
    ├── products.csv              # 商品数据
    ├── users.csv                 # 用户数据
    └── sales.csv                 # 销售记录
```

## CSV文件格式

### products.csv（商品信息）
```csv
id,name,price,stock
1,康师傅方便面,5.00,100
2,可口可乐,3.50,200
3,薯片,4.50,50
```

### users.csv（用户账户）
```csv
username,password
admin,admin123
```

### sales.csv（销售记录）
```csv
id,product_id,product_name,quantity,price,total,time
1,1,康师傅方便面,2,5.00,10.00,2024-01-15 10:30:00
2,2,可口可乐,1,3.50,3.50,2024-01-15 10:35:00
```

## 界面设计

### 前台主界面
```
┌─────────────────────────────────────┐
│  自动售货机              [管理]     │
├─────────────────────────────────────┤
│  ┌────────┐ ┌────────┐ ┌────────┐  │
│  │商品1   │ │商品2   │  │商品3   │   │
│  │¥5.00   │ │¥3.50   │ │¥4.50   │  │
│  │库存:100│ │库存:200│  │库存:50 │  │
│  │[-] 0 [+]│ │[-] 0 [+]│ │[-] 0 [+]│  │
│  └────────┘ └────────┘ └────────┘  │
│  ...（支持滚动查看更多商品）        │
├─────────────────────────────────────┤
│  总价: ¥0.00                        │
│            [购买]                   │
└─────────────────────────────────────┘
```

### 登录界面
```
┌─────────────────────────────────────┐
│          后台管理系统                │
├─────────────────────────────────────┤
│                                     │
│  用户名: [________]                 │
│  密码:   [________]                 │
│                                     │
│         [登录]   [取消]             │
│                                     │
└─────────────────────────────────────┘
```

### 后台管理界面
```
┌─────────────────────────────────────┐
│  商品管理            [返回前台]     │
├─────────────────────────────────────┤
│  ┌───────────────────────────────┐  │
│  │ID 名称        价格  库存      │  │
│  │1  康师傅方便面 ¥5.00 100  [删]│  │
│  │2  可口可乐    ¥3.50 200  [删]│  │
│  │3  薯片        ¥4.50 50   [删]│  │
│  └───────────────────────────────┘  │
│  [添加商品]  [修改商品]              │
└─────────────────────────────────────┘
```

## 核心模块接口

### CSV处理模块
```c
// csv_handler.h
int csv_read_products(Product *products, int max_count);
int csv_write_products(Product *products, int count);
int csv_add_sale_record(int product_id, const char *name, int qty, float price);
int csv_verify_user(const char *username, const char *password);
```

### 数据管理模块
```c
// data_manager.h
int data_init(void);
int data_add_product(const char *name, float price, int stock);
int data_delete_product(int id);
int data_update_product(int id, float price, int stock);
Product* data_get_product(int id);
Product* data_get_all_products(int *count);
int data_purchase_product(int id, int quantity);
void data_save_all(void);
```

### UI模块
```c
// ui_main.h
lv_obj_t* ui_main_create(void);
void ui_main_refresh(void);
void ui_main_destroy(void);

// ui_login.h
lv_obj_t* ui_login_create(void);
int ui_login_check_auth(void);
void ui_login_destroy(void);

// ui_admin.h
lv_obj_t* ui_admin_create(void);
void ui_admin_refresh(void);
void ui_admin_destroy(void);
```

## 技术实现要点

1. **CSV文件处理**
   - 使用标准C库文件操作（fopen, fread, fwrite）
   - 支持UTF-8中文编码
   - 实现CSV解析和生成函数

2. **LVGL界面设计**
   - 使用lv_obj, lv_btn, lv_label等基础组件
   - 商品列表采用网格布局（3列），支持滚动
   - 使用lv_scr_load()实现页面切换

3. **数据管理**
   - 程序启动时从CSV加载数据到内存
   - 数据修改后立即保存到CSV
   - 购买时自动扣减库存并保存销售记录

4. **代码规范**
   - 每个源文件不超过500行
   - 模块化设计，功能单一
   - 添加必要的注释和错误处理

## 开发环境要求

- **LVGL版本**: 8.x或以上
- **编译器**: GCC
- **操作系统**: Linux
- **显示分辨率**: 800x480
- **输入设备**: 触摸屏或鼠标

## 验收标准

1. ✅ 程序可以正常启动和运行
2. ✅ 前台商品列表正常显示（名称、价格、库存）
3. ✅ 可以正常选择商品数量并计算总价
4. ✅ 购买功能正常（库存扣减、销售记录保存）
5. ✅ 后台登录功能正常（固定账号密码）
6. ✅ 后台可以添加、删除、修改商品
7. ✅ 数据正确保存到CSV文件
8. ✅ 代码符合规范（单文件<500行）

## 注意事项

1. **代码行数限制**: 严格遵守单文件不超过500行的要求，通过模块化拆分实现
2. **CSV文件**: 所有数据使用CSV格式存储，不使用数据库
3. **中文支持**: 确保CSV文件和界面支持中文显示（UTF-8编码）
4. **错误处理**: 添加必要的错误处理（库存不足、登录失败等）
5. **内存管理**: 注意动态内存的分配和释放，避免内存泄漏
6. **文件路径**: 使用相对路径，确保可移植性

---

**制定日期**: 2024年
