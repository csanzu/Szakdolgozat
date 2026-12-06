idf_component_register(SRCS "app_main.c" "wifi_sta.c" "time_sync.c"
                       PRIV_REQUIRES
                       	spi_flash
                       	bootloader_support
                       	esp_app_format
                       	app_update
                       	esp_timer
                       	esp_event
                       	esp_netif
                       	esp_wifi
                       	nvs_flash
                       	wpa_supplicant
                       	lwip
                       INCLUDE_DIRS ".")
