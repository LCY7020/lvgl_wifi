#ifndef __LVGL_PORT_H__
#define __LVGL_PORT_H__ 
 
#include "esp_lvgl_port.h"
#include "lvgl.h" 
#include "spilcd.h"  

/**
 * @brief       初始化LVGL
 * @param       无
 * @retval      esp_err_t
 */
esp_err_t app_lvgl_init(void);


#endif