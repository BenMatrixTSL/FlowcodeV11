// CRC: 0796FC1E6A776AF9156B257209C35258BD4A2ACC4C1A0BB0F006331F8177E9EEDBE2313DD06FE497601C39602E4171B231D0BEA20BB9E6DFE2B25F5791C02C7742C0B9077A84CEC7F45AC627BFDC47977AC68DC3A3B63E0C3E80B9B8BC7C6A6A480156743F1190E7B49F1AF409D61C96948F09DB2F30AE0BA16FB8D3A6971EF6A2D0BD023D5D8DFA4E9A568600A90D65E1AAA3F9717AFC52EAF54DB39CA65553D40765EF942CB299A9B11F738DF98E157155FFA96AF6052926EC7C56629DBAE98C1DA2CA1C23C1D4491272834467F4B2686EA705CB5A3BA11B8C8C57B9F4151AB199F3DBDB5631E4FF59969032B3C9EE5AC5E29CD3C5C64C5A273D8EB62803DE723D20EE850EBFBD549D34A0D5AD11F32ADD0E84FF74B4C81C7C58A313493FB9DAB9F99A9D1EC3646FF949B8D8BFAD15599C160227117CAC
// REVISION: 3.0
// GUID: ADE560DF-E2F6-4E21-96DC-112651141901
// DATE: 01\12\2026
// DIR: FCD\ESP\Batch\components\esp32-camera\sensors\private_include\ov5640.h

#ifndef __OV5640_H__
#define __OV5640_H__

#include "sensor.h"

/**
 * @brief Detect sensor pid
 *
 * @param slv_addr SCCB address
 * @param id Detection result
 * @return
 *     0:       Can't detect this sensor
 *     Nonzero: This sensor has been detected
 */
int esp32_camera_ov5640_detect(int slv_addr, sensor_id_t *id);

/**
 * @brief initialize sensor function pointers
 *
 * @param sensor pointer of sensor
 * @return
 *      Always 0
 */
int esp32_camera_ov5640_init(sensor_t *sensor);

// Autofocus function implementations (in ov5640_af.c)
#if defined(CONFIG_CAMERA_AF_SUPPORT) && CONFIG_CAMERA_AF_SUPPORT
int ov5640_af_is_supported(sensor_t *sensor);
int ov5640_af_init(sensor_t *sensor, uint32_t timeout_ms);
int ov5640_af_set_mode(sensor_t *sensor, int mode);
int ov5640_af_trigger(sensor_t *sensor);
int ov5640_af_get_status(sensor_t *sensor, uint8_t *out_raw, bool *out_focused, bool *out_busy);
int ov5640_af_set_manual_position(sensor_t *sensor, uint16_t position);
#endif

#endif // __OV5640_H__


