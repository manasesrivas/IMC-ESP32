#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

#define WIFI_QUEUE_LENGTH 20
extern QueueHandle_t wifi_queue;
void wifi_queue_init();