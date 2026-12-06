/*
 * SPDX-FileCopyrightText: 2010-2022 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: CC0-1.0
 */

#include <stdio.h>
#include <inttypes.h>
#include "esp_err.h"
#include "sdkconfig.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_chip_info.h"
#include "esp_flash.h"
#include "esp_system.h"
#include "esp_app_desc.h" //verzio checkhez
#include "esp_log.h"	//naplohoz
#include "esp_mac.h"
#include "esp_timer.h"
#include "nvs_flash.h"
#include "wifi_sta.h"
#include "time_sync.h"

//cimke naplozashoz:
static const char *TAG = "app";

// reset oka olvashatoan
static const char *reset_reason_str(esp_reset_reason_t r)
{
    switch (r) {
    case ESP_RST_POWERON:  return "power-on";
    case ESP_RST_SW:       return "software reset";
    case ESP_RST_PANIC:    return "panic";
    case ESP_RST_INT_WDT:  return "interrupt watchdog";
    case ESP_RST_TASK_WDT: return "task watchdog";
    case ESP_RST_WDT:      return "other watchdog";
    case ESP_RST_BROWNOUT: return "brownout";
    default:               return "other";
    }
}

//adatkiiras, fw nev,verzio; wifi mac, reset reason
static void print_info(void)
{
    const esp_app_desc_t *app = esp_app_get_description();
    uint8_t mac[6];
    ESP_ERROR_CHECK(esp_read_mac(mac, ESP_MAC_WIFI_STA));

    ESP_LOGI(TAG, "firmware %s version %s (built %s %s)",
             app->project_name, app->version, app->date, app->time);
    ESP_LOGI(TAG, "device id %02x%02x%02x%02x%02x%02x",
             mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
    ESP_LOGI(TAG, "reset reason: %s", reset_reason_str(esp_reset_reason()));
}


void app_main(void)
{
//nvs a wifihez	
	esp_err_t err = nvs_flash_init();
	if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
	    ESP_ERROR_CHECK(nvs_flash_erase());
	    err = nvs_flash_init();
	}
	ESP_ERROR_CHECK(err);
	
//wifi csatlakozas es check
	if (wifi_sta_connect(20000) != ESP_OK){
	ESP_LOGE(TAG, "no Wi-Fi connection");
	}
	else if (time_sync(20000) != ESP_OK) {
	    ESP_LOGE(TAG, "no time");
	}
	
//ciklusos kiiro megoldas, print_info-val
	print_info();
	int tick = 0;
	for (;;) {
		ESP_LOGI(TAG, "alive, uptime %" PRId64 " s", esp_timer_get_time() / 1000000);
		if (++tick % 12 == 0) {
			print_info();
		}
	vTaskDelay(pdMS_TO_TICKS(10000));
	}
	
//kiiro elso megoldas		
/*		
	//fw neve es verzioja
    const esp_app_desc_t *app = esp_app_get_description();
	ESP_LOGI(TAG, "firmware %s version %s", app->project_name, app->version);
	ESP_LOGI(TAG, "built %s %s", app->date, app->time);
	
	// WIFI MAC cime
	uint8_t mac[6];
	ESP_ERROR_CHECK(esp_read_mac(mac, ESP_MAC_WIFI_STA));
	ESP_LOGI(TAG, "device id %02x%02x%02x%02x%02x%02x",
	         mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
	
	// utolso reset oka
	 ESP_LOGI(TAG, "reset reason: %s", reset_reason_str(esp_reset_reason()));
	
	 // alive 10mp-kent
	 for (;;) {
	     ESP_LOGI(TAG, "alive, uptime %" PRId64 " s", esp_timer_get_time() / 1000000);
	     vTaskDelay(pdMS_TO_TICKS(10000));
	 }
*/	 
			 
//alap generalt kod
    /* Print chip information
    esp_chip_info_t chip_info;
    uint32_t flash_size;
    esp_chip_info(&chip_info);
    printf("This is %s chip with %d CPU core(s), %s%s%s%s, ",
           CONFIG_IDF_TARGET,
           chip_info.cores,
           (chip_info.features & CHIP_FEATURE_WIFI_BGN) ? "WiFi/" : "",
           (chip_info.features & CHIP_FEATURE_BT) ? "BT" : "",
           (chip_info.features & CHIP_FEATURE_BLE) ? "BLE" : "",
           (chip_info.features & CHIP_FEATURE_IEEE802154) ? ", 802.15.4 (Zigbee/Thread)" : "");

    unsigned major_rev = chip_info.revision / 100;
    unsigned minor_rev = chip_info.revision % 100;
    printf("silicon revision v%d.%d, ", major_rev, minor_rev);
    if(esp_flash_get_size(NULL, &flash_size) != ESP_OK) {
        printf("Get flash size failed");
        return;
    }

    printf("%" PRIu32 "MB %s flash\n", flash_size / (uint32_t)(1024 * 1024),
           (chip_info.features & CHIP_FEATURE_EMB_FLASH) ? "embedded" : "external");

    printf("Minimum free heap size: %" PRIu32 " bytes\n", esp_get_minimum_free_heap_size());
*/
}
