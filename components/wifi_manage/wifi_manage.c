#include <stdio.h>
#include "wifi_manage.h"
#include "wifi_queue.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "esp_wifi.h"
#include "esp_log.h"

#include "nvs_flash.h"




static void wifi_scan(void)
{
    if (esp_wifi_scan_start(NULL, true) != ESP_OK) {
        ESP_LOGE("wifi", "No se pudo iniciar el escaneo");
        return;
    }

    uint16_t num = 0;
    esp_wifi_scan_get_ap_num(&num);
    wifi_ap_record_t *records = calloc(num ? num : 1, sizeof(wifi_ap_record_t));
    if (records) {
        uint16_t n = num;
        esp_wifi_scan_get_ap_records(&n, records);
        for (int i = 0; i < n; i++) {
            if (xQueueSend(wifi_queue, &records[i], 0) != pdPASS)
            {
                ESP_LOGW("queue", "Queue llena, AP descartado");
            }
            ESP_LOGI("wifi", "SSID: %s  RSSI: %d", (char *)records[i].ssid, records[i].rssi);
        }
        free(records);
    }
}

static void nvs_init(void)
{
    esp_err_t ret = nvs_flash_init();

    if (ret == ESP_ERR_NVS_NO_FREE_PAGES ||
        ret == ESP_ERR_NVS_NEW_VERSION_FOUND)
    {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }

    ESP_ERROR_CHECK(ret);

    ESP_LOGI("wifi", "NVS inicializada correctamente");
}

static void wifi_init(void)
{
    nvs_init();
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    esp_netif_create_default_wifi_sta();

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    ESP_ERROR_CHECK(esp_wifi_start());
    ESP_LOGI("wifi", "Wi-Fi iniciado en modo estación");
}
void wifi_init_task(void *arg)
{
    (void)arg;
    wifi_init();
    vTaskDelete(NULL);
}

void wifi_scan_task(void * arg){
    (void)arg;
    wifi_scan();
    vTaskDelete(NULL);
}