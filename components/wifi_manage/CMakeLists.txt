idf_component_register(SRCS "wifi_manage.c" "wifi_queue.c"
                    INCLUDE_DIRS "include"
    REQUIRES
        esp_event
        esp_netif
        esp_wifi
        log
        nvs_flash
        freertos

)
