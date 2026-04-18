#include "ui.h"
#include "xl9555.h"


lv_subject_t subject;
static lv_obj_t *add_btn = NULL;
static lv_obj_t *sub_btn = NULL;

/* 函数声明 */
void key_scan_task(void *pvParameters);

/**
 * @brief 按键扫描任务
 * @param pvParameters 任务参数
 */
void key_scan_task(void *pvParameters)
{
  static uint8_t last_key = 0;  // 记录上一次的键值
  
  while (1)
  {
    uint8_t key = xl9555_key_scan(0);  // 0表示不支持连按
    
   
    if (key == KEY1_PRES) /* KEY1按下，模拟增加按钮点击 */
    {
      // 使用LVGL端口锁保护LVGL API调用
      lvgl_port_lock(0);
      // 发送点击事件到增加按钮
      lv_obj_send_event(sub_btn, LV_EVENT_CLICKED, &subject);
      lvgl_port_unlock();
    }
    else if (key == KEY3_PRES) /* KEY3按下，模拟减少按钮点击 */
    {
      // 使用LVGL端口锁保护LVGL API调用
      lvgl_port_lock(0);
      // 发送点击事件到减少按钮
      lv_obj_send_event(add_btn, LV_EVENT_CLICKED, &subject);
      lvgl_port_unlock();
    }

    vTaskDelay(pdMS_TO_TICKS(100));/* 100ms扫描一次，给其他任务更多执行时间 */
  }
}

void add_btn_click_cb(lv_event_t * e)
{
  lv_subject_t * subject = lv_event_get_user_data(e);
  lv_subject_set_int(subject, lv_subject_get_int(subject) + 1);
}

void sub_btn_click_cb(lv_event_t * e)
{
  lv_subject_t * subject = lv_event_get_user_data(e);
  lv_subject_set_int(subject, lv_subject_get_int(subject) - 1);
}

void temp_obs_cb(lv_observer_t * observer, lv_subject_t * subject)
{
  int32_t value = lv_subject_get_int(subject);
  int32_t old_value = lv_subject_get_previous_int(subject);
  printf("value: %d, old_value: %d\n", value, old_value);
}


void dropdown_event_cb(lv_event_t * e)
{
  lv_obj_t * dropdown = lv_event_get_target(e);

  int32_t selected = lv_dropdown_get_selected(dropdown);
  if(selected == 0)
  {
    lv_translation_set_language("en");
  }
  else if(selected == 1)
  {
    lv_translation_set_language("chinese");
  }
}

void label_event_cb(lv_event_t * e)
{
  lv_obj_t *label = lv_event_get_target(e);
  const char *tag = lv_event_get_user_data(e);
  lv_label_set_text(label, lv_tr(tag));
}


static const char * const languages[] = {"en", "chinese", NULL};
static const char * const tags[] = {"Obs", "Translation",  NULL};
static const char * const translations[] = {
    "Obs", "观察者",
    "Translation", "翻译",
};

/**
 * @brief 初始化UI
 *
 */
void ui_init(void)
{
  lv_translation_add_static(languages, tags, translations);

  lv_translation_set_language("en");

  lv_obj_t *src = lv_screen_active();

  lv_obj_t *tab_view = lv_tabview_create(src);

  lv_obj_set_size(tab_view, LV_PCT(100), LV_PCT(100));

  lv_obj_t *obs_tab = lv_tabview_add_tab(tab_view, lv_tr("Obs"));
  lv_obj_t *translation_tab = lv_tabview_add_tab(tab_view, lv_tr("Translation"));

  lv_obj_t *table_bar = lv_tabview_get_tab_bar(tab_view);
  for(uint8_t i = 0; i < 2; i++)
  {
    lv_obj_t *btn = lv_obj_get_child(table_bar, i);
    lv_obj_t *label = lv_obj_get_child(btn, 0);
    lv_obj_add_event_cb(label, label_event_cb, LV_EVENT_TRANSLATION_LANGUAGE_CHANGED, (void *)tags[i]);
  }

  lv_subject_init_int(&subject,10);

  lv_observer_t * observer = lv_subject_add_observer(&subject, temp_obs_cb, NULL);

  add_btn = lv_btn_create(obs_tab);
  lv_obj_set_size(add_btn, 50, 50);
  lv_obj_align(add_btn, LV_ALIGN_CENTER, -50, 0);
  lv_obj_add_event_cb(add_btn, add_btn_click_cb, LV_EVENT_CLICKED, &subject);

  lv_obj_t *label = lv_label_create(add_btn);
  lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);
  lv_label_set_text(label, LV_SYMBOL_PLUS);

  sub_btn = lv_btn_create(obs_tab);
  lv_obj_set_size(sub_btn, 50, 50);
  lv_obj_align(sub_btn, LV_ALIGN_CENTER, 50, 0);
  lv_obj_add_event_cb(sub_btn, sub_btn_click_cb, LV_EVENT_CLICKED, &subject);

  lv_obj_t *label1 = lv_label_create(sub_btn);
  lv_obj_align(label1, LV_ALIGN_CENTER, 0, 0);
  lv_label_set_text(label1, LV_SYMBOL_MINUS);

  lv_obj_t *label3 = lv_label_create(obs_tab);
  lv_obj_align(label3, LV_ALIGN_TOP_MID, 0, 50);
  lv_label_bind_text(label3, &subject, "temp: %d");

  lv_obj_t * slider = lv_slider_create(obs_tab);
  lv_obj_set_size(slider, 200, 20);
  lv_obj_align(slider, LV_ALIGN_BOTTOM_MID, 0, -50);
  lv_slider_set_range(slider, -100, 100);
  lv_slider_bind_value(slider, &subject);

  lv_obj_t * dropdown = lv_dropdown_create(translation_tab);

  lv_dropdown_set_options(dropdown, "en\n"
                                    "中文");

  lv_obj_add_event_cb(dropdown, dropdown_event_cb, LV_EVENT_VALUE_CHANGED, NULL);

  xTaskCreate(key_scan_task, "key_task", 4096, NULL, 5, NULL);
}