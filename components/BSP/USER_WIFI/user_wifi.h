#ifndef __USER_WIFI_H__
#define __USER_WIFI_H__

#include "esp_wifi.h"
#include "esp_err.h"
#include "esp_system.h"
#include "esp_log.h"
#include <string.h>
#include <stdio.h>

/**
 * @brief       WiFi扫描功能实现
 * @details     此函数用于扫描附近的WiFi网络，包括初始化WiFi模块、扫描网络、
 *              获取扫描结果并在LCD屏幕上显示WiFi信息。函数会扫描最多12个
 *              WiFi网络，并在LCD右侧区域显示SSID名称，同时在串口输出详细
 *              的WiFi信息包括信号强度、认证模式、加密方式和信道等。
 * @param       无
 * @retval      无
 * @note        此函数会阻塞直到扫描完成，扫描时间取决于附近WiFi网络的数量
 */
void wifi_scan(void);

#endif