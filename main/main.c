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