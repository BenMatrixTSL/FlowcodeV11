// CRC: 0796FC1E6A776AF9156B257209C35258BD4A2ACC4C1A0BB0F006331F8177E9EEDBE2313DD06FE497601C39602E4171B231D0BEA20BB9E6DFE2B25F5791C02C7718DF2B4ACF607DED6CE89D8463718D5E5181B29E18850F712B26F363A2F05B3B4E7C6FD36A1F5FDB8E90684EDD5A8C6476B3116077175A1381E00FF4B74605E603D30EAFF24FAC1A66BFFF963A400906E1AAA3F9717AFC52EAF54DB39CA65553D40765EF942CB299A9B11F738DF98E155B8A1EA8118F8084E0A3EF38AC456A1DED50C051EFDAB4B2EC6B59CB0329A12F0DEC657C08EEFEC238F06580C563729FC896668454A04DDFB8457535AEC5436C3BF8F0613ACCDA4C782158F9A79A73695D014FBCC70A0131549D34A0D5AD11F30ADBBE6DA29994468D24215FCEBB8D2E70C55592EC8525C24A53779878588293DF04F96FE36F6B2B
// REVISION: 3.0
// GUID: B93B4D51-4C16-44BF-94FD-307F5207B133
// DATE: 01\12\2026
// DIR: FCD\ESP\Batch\components\esp32-camera\driver\private_include\cam_hal.h
// Copyright 2010-2020 Espressif Systems (Shanghai) PTE LTD
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#pragma once

#include "esp_camera.h"


#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Uninitialize the lcd_cam module
 *
 * @param handle Provide handle pointer to release resources
 *
 * @return
 *     - ESP_OK Success
 *     - ESP_FAIL Uninitialize fail
 */
esp_err_t cam_deinit(void);

/**
 * @brief Initialize the lcd_cam module
 *
 * @param config Configurations - see lcd_cam_config_t struct
 *
 * @return
 *     - ESP_OK Success
 *     - ESP_ERR_INVALID_ARG Parameter error
 *     - ESP_ERR_NO_MEM No memory to initialize lcd_cam
 *     - ESP_FAIL Initialize fail
 */
esp_err_t cam_init(const camera_config_t *config);

esp_err_t cam_config(const camera_config_t *config, framesize_t frame_size, uint16_t sensor_pid);

void cam_stop(void);

void cam_start(void);

camera_fb_t *cam_take(TickType_t timeout);

void cam_give(camera_fb_t *dma_buffer);

void cam_give_all(void);

bool cam_get_available_frames(void);

void cam_set_psram_mode(bool enable);
bool cam_get_psram_mode(void);

#ifdef __cplusplus
}
#endif


