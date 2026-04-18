#include "user_wifi.h"


#define DEFAULT_SCAN_LIST_SIZE  12
static const char *TAG = "scan";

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
void wifi_scan(void)
{
    char lcd_buff[100] = {0};  /* LCD显示缓冲区 */
    
    /* 初始化网络接口，为WiFi功能提供基础支持 */
    ESP_ERROR_CHECK(esp_netif_init());
    
    /* 创建事件循环，用于处理WiFi相关的事件 */
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    
    /* 创建默认的STA(工作站)模式网络接口 */
    esp_netif_t *sta_netif = esp_netif_create_default_wifi_sta();
    assert(sta_netif);
    
    /* 初始化WiFi配置为默认值 */
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));

    /* 定义扫描相关变量 */
    uint16_t number = DEFAULT_SCAN_LIST_SIZE;          /* 最大扫描数量 */
    wifi_ap_record_t ap_info[DEFAULT_SCAN_LIST_SIZE];  /* 存储AP信息的数组 */
    uint16_t ap_count = 0;                             /* 实际扫描到的AP数量 */
    memset(ap_info, 0, sizeof(ap_info));               /* 清空AP信息数组 */
    
    /* 设置WiFi为STA(工作站)模式，用于扫描网络 */
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    
    /* 启动WiFi模块 */
    ESP_ERROR_CHECK(esp_wifi_start());
    
    /* 开始扫描附近的WiFi网络，使用阻塞模式等待扫描完成 */
    ESP_ERROR_CHECK(esp_wifi_scan_start(NULL, true));
    
    /* 获取扫描到的AP(接入点)数量 */
    ESP_ERROR_CHECK(esp_wifi_scan_get_ap_num(&ap_count));
    
    /* 获取扫描到的AP详细信息列表 */
    ESP_ERROR_CHECK(esp_wifi_scan_get_ap_records(&number, ap_info));

    /* 输出扫描到的AP总数到日志 */
    ESP_LOGI(TAG, "Total APs scanned = %u", ap_count);
    
    /* 遍历扫描结果，显示每个WiFi网络的详细信息 */
    for (int i = 0; (i < DEFAULT_SCAN_LIST_SIZE) && (i < ap_count); i++)
    {
        /* 输出WiFi详细信息到串口日志 */
        ESP_LOGI(TAG, "SSID \t\t%s", ap_info[i].ssid);        /* 网络名称 */
        ESP_LOGI(TAG, "RSSI \t\t%d", ap_info[i].rssi);        /* 信号强度 */
        
        ESP_LOGI(TAG, "Channel \t\t%d\n", ap_info[i].primary); /* 信道信息 */
    }
}
