// CRC: 0796FC1E6A776AF9156B257209C35258BD4A2ACC4C1A0BB0F006331F8177E9EEDBE2313DD06FE497601C39602E4171B231D0BEA20BB9E6DFE2B25F5791C02C7718DF2B4ACF607DED6CE89D8463718D5E4FBD8DE2DD83449662AD76C26ED0725278A300B6D447005FFABF1024E16F3C253DD9B93B05657887254DBFA9211B4C6EE1AAA3F9717AFC52EAF54DB39CA65553D40765EF942CB299A9B11F738DF98E15C607612C923419AE8E58DDC3E0963CD86EF80656E6BCA4476539BBB91EFA3AC772E17F2EAC13274CD5834E302CFC0E4B66E96AEA363EC99BC01ECBFB68F66FD1798D01A1B993D33402910218443A8A04AD01D95B5C2AC90D549D34A0D5AD11F312D9E333A9049F12588B240806F86B1011D1130002C6014C8D531F270564038E47F47A97AF8C57FD
// REVISION: 2.0
// GUID: F9EC7A30-38C1-455A-A00E-49E9448F2AE1
// DATE: 01\12\2026
// DIR: FCD\ESP\Batch\components\esp32-camera\driver\esp_camera_af.c
#include "sdkconfig.h"

#include "esp_camera_af.h"

#include <string.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_timer.h"

#ifndef CONFIG_CAMERA_AF_DEFAULT_TIMEOUT_MS
#define CONFIG_CAMERA_AF_DEFAULT_TIMEOUT_MS 2000
#endif

#if defined(CONFIG_CAMERA_AF_SUPPORT) && CONFIG_CAMERA_AF_SUPPORT

#if defined(ARDUINO_ARCH_ESP32) && defined(CONFIG_ARDUHAL_ESP_LOG)
#include "esp32-hal-log.h"
#define TAG ""
#else
#include "esp_log.h"
#if CONFIG_LOG_DEFAULT_LEVEL > 0
static const char *TAG = "camera_af";
#endif
#endif

static uint32_t s_default_timeout_ms = CONFIG_CAMERA_AF_DEFAULT_TIMEOUT_MS;

bool esp_camera_af_is_supported(const sensor_t *sensor)
{
    if (!sensor || !sensor->af_is_supported) {
        return false;
    }
    return sensor->af_is_supported((sensor_t *)sensor) != 0;
}

esp_err_t esp_camera_af_init(sensor_t *sensor, const esp_camera_af_config_t *config)
{
    if (!sensor || !config) {
        return ESP_ERR_INVALID_ARG;
    }

    if (config->timeout_ms) {
        s_default_timeout_ms = config->timeout_ms;
    }

    if (!esp_camera_af_is_supported(sensor)) {
        return ESP_ERR_NOT_SUPPORTED;
    }

    if (!sensor->af_init) {
        return ESP_ERR_NOT_SUPPORTED;
    }

    int ret = sensor->af_init(sensor, s_default_timeout_ms);
    if (ret < 0) {
        ESP_LOGE(TAG, "AF init failed");
        return ESP_FAIL;
    }

    return esp_camera_af_set_mode(sensor, config->mode);
}

esp_err_t esp_camera_af_set_mode(sensor_t *sensor, esp_camera_af_mode_t mode)
{
    if (!sensor) {
        return ESP_ERR_INVALID_ARG;
    }
    if (!esp_camera_af_is_supported(sensor)) {
        return ESP_ERR_NOT_SUPPORTED;
    }

    if (!sensor->af_set_mode) {
        return ESP_ERR_NOT_SUPPORTED;
    }

    int ret = sensor->af_set_mode(sensor, (int)mode);
    return (ret == 0) ? ESP_OK : ESP_FAIL;
}

esp_err_t esp_camera_af_trigger(sensor_t *sensor)
{
    if (!sensor) {
        return ESP_ERR_INVALID_ARG;
    }
    if (!esp_camera_af_is_supported(sensor)) {
        return ESP_ERR_NOT_SUPPORTED;
    }

    if (!sensor->af_trigger) {
        return ESP_ERR_NOT_SUPPORTED;
    }

    int ret = sensor->af_trigger(sensor);
    return (ret == 0) ? ESP_OK : ESP_FAIL;
}

esp_err_t esp_camera_af_get_status(sensor_t *sensor, esp_camera_af_status_t *out_status)
{
    if (!sensor || !out_status) {
        return ESP_ERR_INVALID_ARG;
    }
    if (!esp_camera_af_is_supported(sensor)) {
        return ESP_ERR_NOT_SUPPORTED;
    }

    if (!sensor->af_get_status) {
        return ESP_ERR_NOT_SUPPORTED;
    }

    memset(out_status, 0, sizeof(*out_status));
    int ret = sensor->af_get_status(sensor, &out_status->raw, &out_status->focused, &out_status->busy);
    return (ret == 0) ? ESP_OK : ESP_FAIL;
}

esp_err_t esp_camera_af_wait(sensor_t *sensor, uint32_t timeout_ms, esp_camera_af_status_t *out_status)
{
    if (!sensor || !out_status) {
        return ESP_ERR_INVALID_ARG;
    }
    if (!esp_camera_af_is_supported(sensor)) {
        return ESP_ERR_NOT_SUPPORTED;
    }

    if (!timeout_ms) {
        timeout_ms = s_default_timeout_ms;
    }

    const uint64_t start = esp_timer_get_time();
    while (true) {
        esp_err_t ret = esp_camera_af_get_status(sensor, out_status);
        if (ret != ESP_OK) {
            return ret;
        }

        if (!out_status->busy) {
            return ESP_OK;
        }

        if (timeout_ms && ((esp_timer_get_time() - start) / 1000ULL) > timeout_ms) {
            return ESP_ERR_TIMEOUT;
        }

        vTaskDelay(pdMS_TO_TICKS(5));
    }
}

esp_err_t esp_camera_af_set_manual_position(sensor_t *sensor, uint16_t position)
{
    if (!sensor) {
        return ESP_ERR_INVALID_ARG;
    }
    if (!esp_camera_af_is_supported(sensor)) {
        return ESP_ERR_NOT_SUPPORTED;
    }

    if (!sensor->af_set_manual_position) {
        return ESP_ERR_NOT_SUPPORTED;
    }

    int ret = sensor->af_set_manual_position(sensor, position);
    return (ret == 0) ? ESP_OK : ESP_FAIL;
}

#else // CONFIG_CAMERA_AF_SUPPORT

bool esp_camera_af_is_supported(const sensor_t *sensor)
{
    (void)sensor;
    return false;
}

esp_err_t esp_camera_af_init(sensor_t *sensor, const esp_camera_af_config_t *config)
{
    (void)sensor;
    (void)config;
    return ESP_ERR_NOT_SUPPORTED;
}

esp_err_t esp_camera_af_set_mode(sensor_t *sensor, esp_camera_af_mode_t mode)
{
    (void)sensor;
    (void)mode;
    return ESP_ERR_NOT_SUPPORTED;
}

esp_err_t esp_camera_af_trigger(sensor_t *sensor)
{
    (void)sensor;
    return ESP_ERR_NOT_SUPPORTED;
}

esp_err_t esp_camera_af_get_status(sensor_t *sensor, esp_camera_af_status_t *out_status)
{
    (void)sensor;
    (void)out_status;
    return ESP_ERR_NOT_SUPPORTED;
}

esp_err_t esp_camera_af_wait(sensor_t *sensor, uint32_t timeout_ms, esp_camera_af_status_t *out_status)
{
    (void)sensor;
    (void)timeout_ms;
    (void)out_status;
    return ESP_ERR_NOT_SUPPORTED;
}

esp_err_t esp_camera_af_set_manual_position(sensor_t *sensor, uint16_t position)
{
    (void)sensor;
    (void)position;
    return ESP_ERR_NOT_SUPPORTED;
}

#endif // CONFIG_CAMERA_AF_SUPPORT

