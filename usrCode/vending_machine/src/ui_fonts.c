#include "vending_machine/include/ui_fonts.h"
#include "lvgl/src/libs/freetype/lv_freetype.h"
#include <stdio.h>
#include <stdbool.h>
#include <unistd.h>
#include <limits.h>

// SimKai 字体变量定义
lv_font_t *simkai_font_12 = NULL;
lv_font_t *simkai_font_14 = NULL;
lv_font_t *simkai_font_16 = NULL;
lv_font_t *simkai_font_18 = NULL;
lv_font_t *simkai_font_20 = NULL;

// 初始化 SimKai 字体（统一实现）
void ui_fonts_init(void) {
    static bool freetype_inited = false;
    if (!freetype_inited) {
        // 初始化 FreeType
        if (!lv_freetype_init(0, 0, 0)) {
            printf("Error: Failed to initialize FreeType\n");
            return;
        }
        freetype_inited = true;
    }
    
    // 获取字体文件路径
    static char font_path[PATH_MAX];
    static bool path_set = false;
    if (!path_set) {
        char cwd[PATH_MAX];
        if (getcwd(cwd, sizeof(cwd)) != NULL) {
            snprintf(font_path, sizeof(font_path), "%s/img/simkai.ttf", cwd);
        } else {
            snprintf(font_path, sizeof(font_path), "img/simkai.ttf");
        }
        path_set = true;
    }
    
    static lv_ft_info_t info;
    info.name = font_path;
    info.style = FT_FONT_STYLE_NORMAL;
    info.mem = NULL;
    
    // 12号字体
    info.weight = 12;
    if (lv_ft_font_init(&info)) {
        simkai_font_12 = info.font;
    }
    
    // 14号字体
    info.weight = 14;
    if (lv_ft_font_init(&info)) {
        simkai_font_14 = info.font;
    }
    
    // 16号字体
    info.weight = 16;
    if (lv_ft_font_init(&info)) {
        simkai_font_16 = info.font;
    }
    
    // 18号字体
    info.weight = 18;
    if (lv_ft_font_init(&info)) {
        simkai_font_18 = info.font;
    }
    
    // 20号字体
    info.weight = 20;
    if (lv_ft_font_init(&info)) {
        simkai_font_20 = info.font;
    }
}

