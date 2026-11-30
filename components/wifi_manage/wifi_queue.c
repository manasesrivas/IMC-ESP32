#include "wifi_queue.h"
#include "esp_wifi.h"
QueueHandle_t wifi_queue = NULL;
void wifi_queue_init(){
    wifi_queue = xQueueCreate(
        WIFI_QUEUE_LENGTH,
        sizeof(wifi_ap_record_t)
    );
}