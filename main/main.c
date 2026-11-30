#include <stdint.h>
#include "display_config.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "lvgl.h"
#include "ui.h"
#include "esp_log.h"
#include "wifi_manage.h"
#include "esp_wifi.h"
#include "wifi_queue.h"
static const char *TAG = "wifi";

#define LVGL_TASK_STACK_SIZE 8192
#define LVGL_TASK_PRIORITY   5
#define LVGL_TASK_CORE       0
wifi_ap_record_t ap;

static void ui_wifiscreen_created(lv_event_t * e){
    xTaskCreate(wifi_scan_task, "scan", 4096, NULL, 5, NULL);
}

static void msgbox_close_cb(lv_event_t * e){
    lv_obj_t * mbox = lv_event_get_user_data(e);
    lv_obj_t * kb = lv_obj_get_child(mbox, -1);
    if(kb && lv_obj_check_type(kb, &lv_keyboard_class)) lv_obj_del(kb);
    lv_obj_del(mbox);
}

static void ta_event_cb(lv_event_t * e){
    lv_obj_t * ta = lv_event_get_target(e);
    lv_obj_t * kb = lv_event_get_user_data(e);
    if(lv_event_get_code(e) == LV_EVENT_FOCUSED) {
        lv_keyboard_set_textarea(kb, ta);
        lv_obj_remove_flag(kb, LV_OBJ_FLAG_HIDDEN);
    } else if(lv_event_get_code(e) == LV_EVENT_DEFOCUSED) {
        lv_keyboard_set_textarea(kb, NULL);
        lv_obj_add_flag(kb, LV_OBJ_FLAG_HIDDEN);
    }
}

static void create_msg(lv_event_t * e){
    lv_obj_t * btn = lv_event_get_target(e);
    const char * ssid = lv_list_get_button_text(ui_list_wifi, btn);

    lv_obj_t * mbox = lv_msgbox_create(NULL);
    lv_msgbox_add_title(mbox, ssid);
    lv_obj_t * btn_close = lv_msgbox_add_close_button(mbox);
    // lv_obj_add_event_cb(btn_close, msgbox_close_cb, LV_EVENT_CLICKED, mbox);

    lv_obj_t * ta = lv_textarea_create(mbox);
    lv_textarea_set_one_line(ta, true);
    lv_textarea_set_placeholder_text(ta, "Contrasena");
    lv_obj_set_width(ta, lv_pct(100));

    lv_obj_t * kb = lv_keyboard_create(lv_layer_top());
    lv_obj_set_size(kb, lv_pct(100), 150);
    lv_obj_add_flag(kb, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_event_cb(ta, ta_event_cb, LV_EVENT_FOCUSED, kb);
    lv_obj_add_event_cb(ta, ta_event_cb, LV_EVENT_DEFOCUSED, kb);
    lv_keyboard_set_textarea(kb, ta);
}

lv_obj_t * list_button = NULL;
static void lvgl_task(void *arg)
{
    (void)arg;
    lv_obj_add_event_cb(ui_ScreenFimware, ui_wifiscreen_created, LV_EVENT_SCREEN_LOADED, NULL);
    while (1)
    {
        if (xQueueReceive(wifi_queue, &ap, 1) == pdPASS)
            {
            char ssid[33];

            snprintf(ssid, sizeof(ssid), "%s", (char *)ap.ssid);
            list_button = lv_list_add_button(ui_list_wifi, NULL, ssid);
            lv_obj_add_event_cb(list_button, create_msg, LV_EVENT_RELEASED, NULL);
        }
        lv_task_handler();
        vTaskDelay(pdMS_TO_TICKS(5));
    }
}
 


void app_main(void)
{
    init_display();
    ui_init();
    wifi_queue_init();


    xTaskCreatePinnedToCore(lvgl_task, "lvgl", LVGL_TASK_STACK_SIZE, NULL,
        LVGL_TASK_PRIORITY, NULL, LVGL_TASK_CORE);

    xTaskCreate(wifi_init_task, "wifi", 6144, NULL, 5, NULL);
}