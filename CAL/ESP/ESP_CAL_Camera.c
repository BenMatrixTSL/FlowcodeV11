// CRC: 84D9E1FE72EA3BCC519B65499DB4B2BCC2E928A318D32B862581E6BBE90394A0736634D71AC3F2A242E9609DFDCB5E08E1AAA3F9717AFC52EAF54DB39CA65553D40765EF942CB299A9B11F738DF98E15C7D9136A9DCA6AAE813E2D2D05FC25295A83E5B36537BADC309739ADC1B7372B60A0538EF7A059D36AC4CAFEE4909255A4F6135D2FF54BA6923B3C0CCA2B0AD29EB98EC97709536DE5C38D70264729F806E289E88807B31E549D34A0D5AD11F3EBEAD9A048BC2049A8B170EBEE8A9A5356A0ED21312424B353C738B67729C4F08AC626FF3259D902
// REVISION: 2.0
// GUID: CB08D5BC-B84E-49AB-870B-23BB7236BA55
// DATE: 01\12\2026
// DIR: CAL\ESP\ESP_CAL_Camera.c
/*********************************************************************
 *                  Flowcode CAL Camera File
 *
 * File: ESP_CAL_Camera.c
 *
 * (c) 2026 Matrix TSL.
 * http://www.matrixtsl.com
 *
 * Software License Agreement
 *
 * The software supplied herewith by Matrix TSL (the
 * "Company") for its Flowcode graphical programming language is
 * intended and supplied to you, the Company's customer, for use
 * solely and exclusively on the Company's products. The software
 * is owned by the Company, and is protected under applicable
 * copyright laws. All rights are reserved. Any use in violation
 * of the foregoing restrictions may subject the user to criminal
 * sanctions under applicable laws, as well as to civil liability
 * for the breach of the terms and conditions of this licence.
 *
 * THIS SOFTWARE IS PROVIDED IN AN "AS IS" CONDITION. NO WARRANTIES,
 * WHETHER EXPRESS, IMPLIED OR STATUTORY, INCLUDING, BUT NOT LIMITED
 * TO, IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A
 * PARTICULAR PURPOSE APPLY TO THIS SOFTWARE. THE COMPANY SHALL NOT,
 * IN ANY CIRCUMSTANCES, BE LIABLE FOR SPECIAL, INCIDENTAL OR
 * CONSEQUENTIAL DAMAGES, FOR ANY REASON WHATSOEVER.
 *
 * Description:
 *
 *  Parallel (DVP) camera driver for ESP32, ESP32-S2 and ESP32-S3 using
 *  Espressif's esp32-camera component (OV2640, OV3660, OV5640, GC0308 ...).
 *
 *  esp32-camera is not part of ESP-IDF. esp32_build.bat copies it (and
 *  esp_jpeg) from FCD\ESP\Batch\components into the build only when the
 *  generated code contains FC_USES_ESP32_CAMERA, which the Camera (ESP32)
 *  component adds to the header code together with MX_CAL_ESP32_CAMERA.
 *
 *  One frame buffer is held at a time. cam_capture() returns any frame
 *  still held before taking a new one, so a flowchart that forgets to
 *  call Release will not starve the driver of buffers.
 *
 * Configuration defines (emitted by the component properties):
 *
 *  CAM_DEBUG            0/1  Verbose logging via ESP_LOGI
 *  CAM_PIN_PWDN .. CAM_PIN_PCLK   GPIO numbers, -1 = not connected
 *  CAM_XCLK_FREQ        XCLK frequency in Hz (default 20MHz)
 *  CAM_LEDC_TIMER       LEDC timer used to generate XCLK (default 3)
 *  CAM_LEDC_CHANNEL     LEDC channel used to generate XCLK (default 7)
 *  CAM_PIXFORMAT        0=JPEG 1=RGB565 2=Grayscale 3=YUV422
 *  CAM_FRAMESIZE        Index into cam_framesizes[] (see below)
 *  CAM_JPEG_QUALITY     0..63, lower = better quality / larger file
 *  CAM_FB_COUNT         Number of frame buffers (1 or 2)
 *  CAM_FB_LOCATION      0=PSRAM 1=Internal DRAM
 *  CAM_GRAB_MODE        0=When empty 1=Latest
 *
 * Changelog:
 *
 *  date  | by | description
 * -------+----+-----------------------------------------------------
 * 301126 | BR | Created
 */

#include "sdkconfig.h"
#include "esp_idf_version.h"

// Checked before esp_camera.h so the user sees this message rather than a driver error
#if ESP_IDF_VERSION < ESP_IDF_VERSION_VAL(5, 1, 0)
	#error "Camera (ESP32) requires ESP-IDF v5.1 or later"
#endif

#if !defined(CONFIG_IDF_TARGET_ESP32) && !defined(CONFIG_IDF_TARGET_ESP32S2) && !defined(CONFIG_IDF_TARGET_ESP32S3)
	#error "Camera (ESP32) is only supported on ESP32, ESP32-S2 and ESP32-S3 - this chip has no camera interface"
#endif

#include <string.h>
#include "esp_log.h"
#include "esp_err.h"
#include "esp_camera.h"

static const char *CAM_TAG = "camera";


/*********************************************************************
 * Configuration defaults - AI-Thinker ESP32-CAM
 *********************************************************************/
#ifndef CAM_DEBUG
  #define CAM_DEBUG 0
#endif
#ifndef CAM_PIN_PWDN
  #define CAM_PIN_PWDN  32
#endif
#ifndef CAM_PIN_RESET
  #define CAM_PIN_RESET (-1)
#endif
#ifndef CAM_PIN_XCLK
  #define CAM_PIN_XCLK  0
#endif
#ifndef CAM_PIN_SIOD
  #define CAM_PIN_SIOD  26
#endif
#ifndef CAM_PIN_SIOC
  #define CAM_PIN_SIOC  27
#endif
#ifndef CAM_PIN_D7
  #define CAM_PIN_D7    35
#endif
#ifndef CAM_PIN_D6
  #define CAM_PIN_D6    34
#endif
#ifndef CAM_PIN_D5
  #define CAM_PIN_D5    39
#endif
#ifndef CAM_PIN_D4
  #define CAM_PIN_D4    36
#endif
#ifndef CAM_PIN_D3
  #define CAM_PIN_D3    21
#endif
#ifndef CAM_PIN_D2
  #define CAM_PIN_D2    19
#endif
#ifndef CAM_PIN_D1
  #define CAM_PIN_D1    18
#endif
#ifndef CAM_PIN_D0
  #define CAM_PIN_D0    5
#endif
#ifndef CAM_PIN_VSYNC
  #define CAM_PIN_VSYNC 25
#endif
#ifndef CAM_PIN_HREF
  #define CAM_PIN_HREF  23
#endif
#ifndef CAM_PIN_PCLK
  #define CAM_PIN_PCLK  22
#endif
#ifndef CAM_XCLK_FREQ
  #define CAM_XCLK_FREQ 20000000
#endif
#ifndef CAM_LEDC_TIMER
  #define CAM_LEDC_TIMER 3
#endif
#ifndef CAM_LEDC_CHANNEL
  #define CAM_LEDC_CHANNEL 7
#endif
#ifndef CAM_PIXFORMAT
  #define CAM_PIXFORMAT 0
#endif
#ifndef CAM_FRAMESIZE
  #define CAM_FRAMESIZE 1
#endif
#ifndef CAM_JPEG_QUALITY
  #define CAM_JPEG_QUALITY 12
#endif
#ifndef CAM_FB_COUNT
  #define CAM_FB_COUNT 1
#endif
#ifndef CAM_FB_LOCATION
  #define CAM_FB_LOCATION 0
#endif
#ifndef CAM_GRAB_MODE
  #define CAM_GRAB_MODE 0
#endif

#if CAM_DEBUG
  #define CAM_LOGI(...)  ESP_LOGI(CAM_TAG, __VA_ARGS__)
#else
  #define CAM_LOGI(...)
#endif
#define CAM_LOGE(...)    ESP_LOGE(CAM_TAG, __VA_ARGS__)
#define CAM_LOGW(...)    ESP_LOGW(CAM_TAG, __VA_ARGS__)


/*********************************************************************
 * Lookup tables - indices match the component property lists
 *********************************************************************/

// Frame Size property / SetFrameSize parameter
static const framesize_t cam_framesizes[] = {
	FRAMESIZE_QQVGA,	// 0  160 x 120
	FRAMESIZE_QVGA,		// 1  320 x 240
	FRAMESIZE_CIF,		// 2  400 x 296
	FRAMESIZE_HVGA,		// 3  480 x 320
	FRAMESIZE_VGA,		// 4  640 x 480
	FRAMESIZE_SVGA,		// 5  800 x 600
	FRAMESIZE_XGA,		// 6  1024 x 768
	FRAMESIZE_HD,		// 7  1280 x 720
	FRAMESIZE_SXGA,		// 8  1280 x 1024
	FRAMESIZE_UXGA,		// 9  1600 x 1200
};
#define CAM_FRAMESIZE_COUNT (sizeof(cam_framesizes) / sizeof(cam_framesizes[0]))

// Pixel Format property; GetFormat returns the same index
static const pixformat_t cam_pixformats[] = {
	PIXFORMAT_JPEG,		// 0
	PIXFORMAT_RGB565,	// 1
	PIXFORMAT_GRAYSCALE,// 2
	PIXFORMAT_YUV422,	// 3
};
#define CAM_PIXFORMAT_COUNT (sizeof(cam_pixformats) / sizeof(cam_pixformats[0]))


/*********************************************************************
 * State
 *********************************************************************/
static bool        cam_initialised = false;
static camera_fb_t *cam_fb = NULL;			// Frame currently held by the user
static esp_err_t   cam_last_error = ESP_OK;


static MX_UINT8 cam_format_index(pixformat_t fmt)
{
	for (MX_UINT8 i = 0; i < CAM_PIXFORMAT_COUNT; i++)
		if (cam_pixformats[i] == fmt)
			return i;
	return 255;
}

static sensor_t *cam_sensor(void)
{
	if (!cam_initialised)
		return NULL;
	return esp_camera_sensor_get();
}


/*********************************************************************
 * Initialise / Deinitialise
 *********************************************************************/

// Returns 1 on success, 0 on failure - GetError gives the esp_err_t code
static MX_UINT8 cam_initialise(void)
{
	if (cam_initialised)
		return 1;

	camera_fb_location_t fb_location = (CAM_FB_LOCATION == 0) ? CAMERA_FB_IN_PSRAM : CAMERA_FB_IN_DRAM;

#if !CONFIG_SPIRAM
	if (fb_location == CAMERA_FB_IN_PSRAM)
	{
		CAM_LOGW("PSRAM is not enabled in sdkconfig - using internal DRAM for frame buffers. Use a small frame size or enable PSRAM.");
		fb_location = CAMERA_FB_IN_DRAM;
	}
#endif

	camera_config_t config = {
		.pin_pwdn     = CAM_PIN_PWDN,
		.pin_reset    = CAM_PIN_RESET,
		.pin_xclk     = CAM_PIN_XCLK,
		.pin_sccb_sda = CAM_PIN_SIOD,
		.pin_sccb_scl = CAM_PIN_SIOC,
		.pin_d7       = CAM_PIN_D7,
		.pin_d6       = CAM_PIN_D6,
		.pin_d5       = CAM_PIN_D5,
		.pin_d4       = CAM_PIN_D4,
		.pin_d3       = CAM_PIN_D3,
		.pin_d2       = CAM_PIN_D2,
		.pin_d1       = CAM_PIN_D1,
		.pin_d0       = CAM_PIN_D0,
		.pin_vsync    = CAM_PIN_VSYNC,
		.pin_href     = CAM_PIN_HREF,
		.pin_pclk     = CAM_PIN_PCLK,

		.xclk_freq_hz = CAM_XCLK_FREQ,
		.ledc_timer   = (ledc_timer_t)CAM_LEDC_TIMER,
		.ledc_channel = (ledc_channel_t)CAM_LEDC_CHANNEL,

		.pixel_format = cam_pixformats[(CAM_PIXFORMAT < CAM_PIXFORMAT_COUNT) ? CAM_PIXFORMAT : 0],
		.frame_size   = cam_framesizes[(CAM_FRAMESIZE < CAM_FRAMESIZE_COUNT) ? CAM_FRAMESIZE : 1],
		.jpeg_quality = CAM_JPEG_QUALITY,
		.fb_count     = (CAM_FB_COUNT < 1) ? 1 : CAM_FB_COUNT,
		.fb_location  = fb_location,
		.grab_mode    = (CAM_GRAB_MODE == 1) ? CAMERA_GRAB_LATEST : CAMERA_GRAB_WHEN_EMPTY,
	};

	CAM_LOGI("Initialising camera: format %d, size %d, quality %d, %d buffer(s) in %s",
		CAM_PIXFORMAT, CAM_FRAMESIZE, CAM_JPEG_QUALITY, (int)config.fb_count,
		(fb_location == CAMERA_FB_IN_PSRAM) ? "PSRAM" : "DRAM");

	cam_last_error = esp_camera_init(&config);
	if (cam_last_error != ESP_OK)
	{
		CAM_LOGE("esp_camera_init failed: 0x%x (%s)", cam_last_error, esp_err_to_name(cam_last_error));
		return 0;
	}

	cam_initialised = true;

	sensor_t *s = esp_camera_sensor_get();
	if (s)
		CAM_LOGI("Sensor PID 0x%04x detected", s->id.PID);

	return 1;
}

static void cam_deinitialise(void)
{
	if (!cam_initialised)
		return;

	if (cam_fb)
	{
		esp_camera_fb_return(cam_fb);
		cam_fb = NULL;
	}

	cam_last_error = esp_camera_deinit();
	cam_initialised = false;
}


/*********************************************************************
 * Frame capture
 *********************************************************************/

static void cam_release(void)
{
	if (cam_fb)
	{
		esp_camera_fb_return(cam_fb);
		cam_fb = NULL;
	}
}

// Returns 1 if a frame was captured, 0 if not
static MX_UINT8 cam_capture(void)
{
	if (!cam_initialised)
	{
		cam_last_error = ESP_ERR_INVALID_STATE;
		return 0;
	}

	cam_release();

	cam_fb = esp_camera_fb_get();
	if (!cam_fb)
	{
		cam_last_error = ESP_FAIL;
		CAM_LOGE("Frame capture failed");
		return 0;
	}

	cam_last_error = ESP_OK;
	CAM_LOGI("Captured %ux%u frame, %u bytes", cam_fb->width, cam_fb->height, (unsigned)cam_fb->len);
	return 1;
}

static MX_UINT32 cam_get_length(void)
{
	return cam_fb ? (MX_UINT32)cam_fb->len : 0;
}

static MX_UINT16 cam_get_width(void)
{
	return cam_fb ? (MX_UINT16)cam_fb->width : 0;
}

static MX_UINT16 cam_get_height(void)
{
	return cam_fb ? (MX_UINT16)cam_fb->height : 0;
}

// Returns the Pixel Format property index, 255 if no frame / unknown
static MX_UINT8 cam_get_format(void)
{
	return cam_fb ? cam_format_index(cam_fb->format) : 255;
}

static MX_UINT8 cam_get_byte(MX_UINT32 index)
{
	if (!cam_fb || index >= cam_fb->len)
		return 0;
	return cam_fb->buf[index];
}

// Copies up to Count bytes starting at Offset into the user buffer.
// Returns the number of bytes copied.
static MX_UINT32 cam_copy_bytes(MX_UINT8 *buffer, MX_UINT16 bufferLen, MX_UINT32 offset, MX_UINT32 count)
{
	if (!cam_fb || offset >= cam_fb->len)
		return 0;

	if (count > bufferLen)
		count = bufferLen;
	if (count > (cam_fb->len - offset))
		count = cam_fb->len - offset;

	memcpy(buffer, cam_fb->buf + offset, count);
	return count;
}

// Address of the held frame data, for passing to other components without copying.
// 0 if no frame is held.
static MX_UINT32 cam_get_buffer_pointer(void)
{
	return cam_fb ? (MX_UINT32)(uintptr_t)cam_fb->buf : 0;
}


/*********************************************************************
 * Sensor control - all return 1 on success, 0 on failure
 *********************************************************************/

#define CAM_SENSOR_CALL(fn, value)						\
	sensor_t *s = cam_sensor();							\
	if (!s || !s->fn)									\
	{													\
		cam_last_error = ESP_ERR_INVALID_STATE;			\
		return 0;										\
	}													\
	cam_last_error = (s->fn(s, (value)) == 0) ? ESP_OK : ESP_FAIL; \
	return (cam_last_error == ESP_OK) ? 1 : 0;

static MX_UINT8 cam_set_framesize(MX_UINT8 size)
{
	if (size >= CAM_FRAMESIZE_COUNT)
	{
		cam_last_error = ESP_ERR_INVALID_ARG;
		return 0;
	}
	cam_release();		// Frame sizes cannot change while a frame is held
	CAM_SENSOR_CALL(set_framesize, cam_framesizes[size])
}

static MX_UINT8 cam_set_quality(MX_UINT8 quality)
{
	CAM_SENSOR_CALL(set_quality, (quality > 63) ? 63 : quality)
}

static MX_UINT8 cam_set_brightness(MX_SINT8 level)
{
	CAM_SENSOR_CALL(set_brightness, level)
}

static MX_UINT8 cam_set_contrast(MX_SINT8 level)
{
	CAM_SENSOR_CALL(set_contrast, level)
}

static MX_UINT8 cam_set_saturation(MX_SINT8 level)
{
	CAM_SENSOR_CALL(set_saturation, level)
}

static MX_UINT8 cam_set_vflip(MX_UINT8 enable)
{
	CAM_SENSOR_CALL(set_vflip, enable ? 1 : 0)
}

static MX_UINT8 cam_set_hmirror(MX_UINT8 enable)
{
	CAM_SENSOR_CALL(set_hmirror, enable ? 1 : 0)
}

static MX_UINT8 cam_set_special_effect(MX_UINT8 effect)
{
	CAM_SENSOR_CALL(set_special_effect, effect)
}

static MX_UINT8 cam_set_whitebalance_mode(MX_UINT8 mode)
{
	CAM_SENSOR_CALL(set_wb_mode, mode)
}

static MX_UINT8 cam_set_colorbar(MX_UINT8 enable)
{
	CAM_SENSOR_CALL(set_colorbar, enable ? 1 : 0)
}


/*********************************************************************
 * Diagnostics
 *********************************************************************/

// Sensor product ID, e.g. 0x26 = OV2640, 0x3660 = OV3660, 0x5640 = OV5640. 0 if not initialised.
static MX_UINT16 cam_get_sensor_id(void)
{
	sensor_t *s = cam_sensor();
	return s ? (MX_UINT16)s->id.PID : 0;
}

// esp_err_t from the last operation, 0 = ESP_OK
static MX_SINT32 cam_get_error(void)
{
	return (MX_SINT32)cam_last_error;
}

