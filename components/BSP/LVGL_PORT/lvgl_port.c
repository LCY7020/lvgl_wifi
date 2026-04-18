#include "lvgl_port.h"

static lv_display_t *lvgl_disp = NULL;
/**
 * @brief       LVGL显示刷新回调函数
 * @param       disp        显示设备
 * @param       area        刷新区域
 * @param       color_p     颜色数据
 * @retval      无
 */
static void lvgl_flush_cb(lv_display_t *disp, const lv_area_t *area, uint8_t *color_p)
{
    // 写入颜色数据
    esp_lcd_panel_draw_bitmap(panel_handle, area->x1, area->y1, area->x2+1, area->y2+1, (uint16_t *)color_p);
    
    
    // 通知LVGL刷新完成
    lv_display_flush_ready(disp);
}

/**
 * @brief       初始化LVGL
 * @param       无
 * @retval      esp_err_t
 */
esp_err_t app_lvgl_init(void)
{
    /* 初始化LVGL */
    const lvgl_port_cfg_t lvgl_cfg = ESP_LVGL_PORT_INIT_CONFIG();
    esp_err_t err = lvgl_port_init(&lvgl_cfg);
    if (err != ESP_OK) {
        return err;
    }
    
    /* 分配显示缓冲区 */
    static lv_color_t buf1[320 * 20];
    static lv_color_t buf2[320 * 20];
    
    /* 创建显示设备 */
    lvgl_disp = lv_display_create(240, 320);
    if (!lvgl_disp) {
        return ESP_FAIL;
    }
    
    /* 设置刷新回调 */
    lv_display_set_flush_cb(lvgl_disp, lvgl_flush_cb);
    
    /* 设置显示缓冲区 */
    lv_display_set_buffers(lvgl_disp, buf1, buf2, sizeof(buf1), LV_DISPLAY_RENDER_MODE_PARTIAL);
    
    return ESP_OK;
}

