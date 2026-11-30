#pragma once

#include <stdint.h>
#include "esp_err.h"

/* Wi-Fi station start, var az IP-cimre. ESP_OK, ha timeout_ms-on belul kapott IP-t. */
esp_err_t wifi_sta_connect(uint32_t timeout_ms);