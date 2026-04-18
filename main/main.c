/**
 ****************************************************************************************************
 * @file        main.c
 * @author      正点原子团队(ALIENTEK)
 * @version     V1.0
 * @date        2023-08-26
 * @brief       SPILCD实验 + LVGL
 * @license     Copyright (c) 2020-2032, 广州市星翼电子科技有限公司
 ****************************************************************************************************
 * @attention
 *
 * 实验平台:正点原子 ESP32-S3 开发板
 * 在线视频:www.yuanzige.com
 * 技术论坛:www.openedv.com
 * 公司网址:www.alientek.com
 * 购买地址:openedv.taobao.com
 *
 ****************************************************************************************************
 */

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_system.h"
#include "esp_err.h"
#include "nvs_flash.h"
#include "esp_log.h"
#include "led.h"
#include "lv_demos.h"
#include "ui.h"
#include "my_spi.h"
#include "spilcd.h"
#include "lvgl_port.h"
#include "user_wifi.h"

i2c_obj_t i2c0_master;

/**
 * @brief       程序入口
 * @param       无
 * @retval      无
 */
void app_main(void)
{
    esp_err_t ret;

    ret = nvs_flash_init();     /* 初始化NVS */
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND)
    {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ESP_ERROR_CHECK(nvs_flash_init());
    }
    led_init();                         /* 初始化LED */
    i2c0_master = iic_init(I2C_NUM_0);  /* 初始化IIC0 */
    my_spi_init();                      /* 初始化SPI */
    xl9555_init(i2c0_master);           /* IO扩展芯片初始化 */
    spilcd_init();
    
    /* 初始化LVGL */
    esp_err_t err = app_lvgl_init();
    if (err != ESP_OK) {
        while (1) {
            LED_TOGGLE();
            vTaskDelay(100);
        }
    }
    
    wifi_scan();
    /* 创建LVGL界面 */
    lvgl_port_lock(0);
    ui_init();
    lvgl_port_unlock();

    while (1)
    {
        LED_TOGGLE();
        vTaskDelay(1000);
    }
}