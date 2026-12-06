#pragma once

#include <stdint.h>
#include "esp_err.h"

// SNTP-szinkron. ESP_OK, ha az ora timeout_ms-on belul beallt
esp_err_t time_sync(uint32_t timeout_ms);