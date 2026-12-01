// CRC: 0796FC1E6A776AF9156B257209C35258BD4A2ACC4C1A0BB0F006331F8177E9EEDBE2313DD06FE497601C39602E4171B231D0BEA20BB9E6DFE2B25F5791C02C778C6B4B7BFA03757448D39E9F8C3C86EA049D8323D2CF410F845790C715CBB04B84F50799C7DA6F8855E4485AC91A7C46EDB6E4E92E6733F5DF33FBFCCA0B41F55C83F397D6E87BCDF85C995928EFE679011496AE222D8A5BBDA9DACA3792E771E1AAA3F9717AFC52EAF54DB39CA65553D40765EF942CB299A9B11F738DF98E15410AE2D366A1E1184E9FEBD3DFDDEF434C37191DDEFE05F66C97C309E781C14B27EFCE13CB092202FFC143BE7D1F03028F1A2EB0978BB5B9AA8D3B86F0ECDF8EB8D8CFBF70A84127826BF718CD4D07B30329886B163E05AC549D34A0D5AD11F3865BA53FA5E4805F1743C64CBED609FD255196CF49353ECA03726B90EC0DA21C535A950711299ED3
// REVISION: 3.0
// GUID: 993F6E10-5C40-4647-889A-74313C012F89
// DATE: 01\12\2026
// DIR: FCD\ESP\Batch\components\esp32-camera\conversions\include\img_converters.h
// Copyright 2015-2025 Espressif Systems (Shanghai) PTE LTD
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
#ifndef _IMG_CONVERTERS_H_
#define _IMG_CONVERTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "esp_camera.h"
#include "jpeg_decoder.h"

typedef size_t (* jpg_out_cb)(void * arg, size_t index, const void* data, size_t len);

/**
 * @brief Convert image buffer to JPEG
 *
 * @param src       Source buffer in RGB565, RGB888, YUYV or GRAYSCALE format
 * @param src_len   Length in bytes of the source buffer
 * @param width     Width in pixels of the source image
 * @param height    Height in pixels of the source image
 * @param format    Format of the source image
 * @param quality   JPEG quality of the resulting image
 * @param cp        Callback to be called to write the bytes of the output JPEG
 * @param arg       Pointer to be passed to the callback
 *
 * @return true on success
 */
bool fmt2jpg_cb(uint8_t *src, size_t src_len, uint16_t width, uint16_t height, pixformat_t format, uint8_t quality, jpg_out_cb cb, void * arg);

/**
 * @brief Convert camera frame buffer to JPEG
 *
 * @param fb        Source camera frame buffer
 * @param quality   JPEG quality of the resulting image
 * @param cp        Callback to be called to write the bytes of the output JPEG
 * @param arg       Pointer to be passed to the callback
 *
 * @return true on success
 */
bool frame2jpg_cb(camera_fb_t * fb, uint8_t quality, jpg_out_cb cb, void * arg);

/**
 * @brief Convert image buffer to JPEG buffer
 *
 * @param src       Source buffer in RGB565, RGB888, YUYV or GRAYSCALE format
 * @param src_len   Length in bytes of the source buffer
 * @param width     Width in pixels of the source image
 * @param height    Height in pixels of the source image
 * @param format    Format of the source image
 * @param quality   JPEG quality of the resulting image
 * @param out       Pointer to be populated with the address of the resulting buffer.
 *                  You MUST free the pointer once you are done with it.
 * @param out_len   Pointer to be populated with the length of the output buffer
 *
 * @return true on success
 */
bool fmt2jpg(uint8_t *src, size_t src_len, uint16_t width, uint16_t height, pixformat_t format, uint8_t quality, uint8_t ** out, size_t * out_len);

/**
 * @brief Convert camera frame buffer to JPEG buffer
 *
 * @param fb        Source camera frame buffer
 * @param quality   JPEG quality of the resulting image
 * @param out       Pointer to be populated with the address of the resulting buffer
 * @param out_len   Pointer to be populated with the length of the output buffer
 *
 * @return true on success
 */
bool frame2jpg(camera_fb_t * fb, uint8_t quality, uint8_t ** out, size_t * out_len);

/**
 * @brief Convert image buffer to BMP buffer
 *
 * @param src       Source buffer in JPEG, RGB565, RGB888, YUYV or GRAYSCALE format
 * @param src_len   Length in bytes of the source buffer
 * @param width     Width in pixels of the source image
 * @param height    Height in pixels of the source image
 * @param format    Format of the source image
 * @param out       Pointer to be populated with the address of the resulting buffer
 * @param out_len   Pointer to be populated with the length of the output buffer
 *
 * @return true on success
 */
bool fmt2bmp(uint8_t *src, size_t src_len, uint16_t width, uint16_t height, pixformat_t format, uint8_t ** out, size_t * out_len);

/**
 * @brief Convert camera frame buffer to BMP buffer
 *
 * @param fb        Source camera frame buffer
 * @param out       Pointer to be populated with the address of the resulting buffer
 * @param out_len   Pointer to be populated with the length of the output buffer
 *
 * @return true on success
 */
bool frame2bmp(camera_fb_t * fb, uint8_t ** out, size_t * out_len);

/**
 * @brief Convert image buffer to RGB888 buffer (used for face detection)
 *
 * @param src       Source buffer in JPEG, RGB565, RGB888, YUYV or GRAYSCALE format
 * @param src_len   Length in bytes of the source buffer
 * @param format    Format of the source image
 * @param rgb_buf   Pointer to the output buffer (width * height * 3)
 *
 * @note Writes to rgb_buf are not bounded. For JPEG input the output size comes
 *       from the image header, so prefer fmt2rgb888_bounded().
 *
 * @return true on success
 */
bool fmt2rgb888(const uint8_t *src_buf, size_t src_len, pixformat_t format, uint8_t * rgb_buf);

/**
 * @brief Convert image buffer to RGB888 buffer, bounded by the output buffer size
 *
 * @param src_buf       Source buffer in JPEG, RGB565, RGB888, YUYV or GRAYSCALE format
 * @param src_len       Length in bytes of the source buffer
 * @param format        Format of the source image
 * @param rgb_buf       Pointer to the output buffer
 * @param rgb_buf_size  Size in bytes of rgb_buf. For JPEG input it must hold
 *                      width * height * 3 bytes of the image declared in its header
 *                      (see esp_jpeg_get_image_info()).
 *
 * @return true on success. false if the output would not fit in rgb_buf_size
 *         bytes (checked before anything is written) or if conversion fails.
 */
bool fmt2rgb888_bounded(const uint8_t *src_buf, size_t src_len, pixformat_t format, uint8_t * rgb_buf, size_t rgb_buf_size);

// Macros for backwards compatibility
#define JPG_SCALE_NONE JPEG_IMAGE_SCALE_0
#define JPG_SCALE_2X   JPEG_IMAGE_SCALE_1_2
#define JPG_SCALE_4X   JPEG_IMAGE_SCALE_1_4
#define JPG_SCALE_8X   JPEG_IMAGE_SCALE_1_8
#define JPG_SCALE_MAX  JPEG_IMAGE_SCALE_1_8

/**
 * @brief Decode JPEG to RGB565
 *
 * @param src       Source JPEG buffer
 * @param src_len   Length in bytes of the source buffer
 * @param out       Pointer to the output buffer
 * @param scale     Output scale
 *
 * @note Writes to out are not bounded; the output size comes from the image
 *       header. Prefer jpg2rgb565_bounded().
 *
 * @return true on success
 */
bool jpg2rgb565(const uint8_t *src, size_t src_len, uint8_t * out, esp_jpeg_image_scale_t scale);

/**
 * @brief Decode JPEG to RGB565, bounded by the output buffer size
 *
 * @param src       Source JPEG buffer
 * @param src_len   Length in bytes of the source buffer
 * @param out       Pointer to the output buffer
 * @param out_size  Size in bytes of out. It must hold (width / N) * (height / N) * 2
 *                  bytes of the image declared in its header, where N is the scale
 *                  divisor (see esp_jpeg_get_image_info()).
 * @param scale     Output scale
 *
 * @return true on success. false if the output would not fit in out_size bytes
 *         (checked before anything is written) or if decoding fails.
 */
bool jpg2rgb565_bounded(const uint8_t *src, size_t src_len, uint8_t * out, size_t out_size, esp_jpeg_image_scale_t scale);

/**
 * @brief Chroma subsampling modes for JPEG encoding.
 *
 * CHROMA_444: full chroma resolution (4:4:4)
 * CHROMA_422: horizontal chroma subsampling (4:2:2)
 * CHROMA_420: horizontal and vertical subsampling (4:2:0)
 */
typedef enum {
    CHROMA_444 = 1,
    CHROMA_422 = 2,
    CHROMA_420 = 3
} chroma_t;

/**
 * @brief Set default chroma subsampling mode for JPEG encoding.
 *
 * @param chroma Chroma subsampling mode (CHROMA_444, CHROMA_422, CHROMA_420)
 */
void jpgSetChroma(chroma_t chroma);

/**
 * @brief Configure RGB565 input byte order for JPEG encoding.
 *
 * Controls how RGB565 source pixel data is interpreted before JPEG conversion.
 * By default, the encoder assumes big-endian byte order (MSB first), which
 * matches most ESP32 camera and frame buffer outputs.
 *
 * @param enable    True to use big-endian RGB565 (default), false for little-endian.
 */
void jpgSetRgb565BE(bool enable);

#ifdef __cplusplus
}
#endif

#endif /* _IMG_CONVERTERS_H_ */


