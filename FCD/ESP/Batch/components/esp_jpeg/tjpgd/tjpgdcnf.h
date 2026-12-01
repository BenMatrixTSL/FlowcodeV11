// CRC: 0796FC1E6A776AF9156B257209C35258BD4A2ACC4C1A0BB0F006331F8177E9EEDBE2313DD06FE497601C39602E4171B2C725EA337E68D571DC1B026F1B5C04E77FC66C6093E340BD7EE5ADB4B7E5238F6391C82EBBAE48022DCADABF318A722F011496AE222D8A5BBDA9DACA3792E771E1AAA3F9717AFC52EAF54DB39CA65553D40765EF942CB299A9B11F738DF98E153A2E4604215B7B17D7EBA3171E1523B3F9C7543969E5B04DDA47D212C8429EFA60E58E5A1BC1C529C5C9DBF35582AC4C547C6DCD5D758934A916560D90E67CBF8E4571CEB0BBC18D1E223EFD640CB8C184CB5363F7EFA36A549D34A0D5AD11F3333D0B1E15C01B6FAC6C0546738DE344E20791565FF78B0F3C4E04E7CDB5FC3F295E1D946A835C79
// REVISION: 2.0
// GUID: 559EBF77-412F-4124-8AF0-6F9F8CAF687C
// DATE: 01\12\2026
// DIR: FCD\ESP\Batch\components\esp_jpeg\tjpgd\tjpgdcnf.h
/*----------------------------------------------*/
/* TJpgDec System Configurations R0.03          */
/*----------------------------------------------*/

#include "sdkconfig.h"

#define JD_SZBUF        CONFIG_JD_SZBUF
/* Specifies size of stream input buffer */

#define JD_FORMAT       CONFIG_JD_FORMAT
/* Specifies output pixel format.
/  0: RGB888 (24-bit/pix)
/  1: RGB565 (16-bit/pix)
/  2: Grayscale (8-bit/pix)
*/

#if defined(CONFIG_JD_USE_SCALE)
#define JD_USE_SCALE    CONFIG_JD_USE_SCALE
#else
#define JD_USE_SCALE    0
#endif
/* Switches output descaling feature.
/  0: Disable
/  1: Enable
*/

#if defined(CONFIG_JD_TBLCLIP)
#define JD_TBLCLIP      CONFIG_JD_TBLCLIP
#else
#define JD_TBLCLIP      0
#endif
/* Use table conversion for saturation arithmetic. A bit faster, but increases 1 KB of code size.
/  0: Disable
/  1: Enable
*/

#define JD_FASTDECODE   CONFIG_JD_FASTDECODE
/* Optimization level
/  0: Basic optimization. Suitable for 8/16-bit MCUs.
/  1: + 32-bit barrel shifter. Suitable for 32-bit MCUs.
/  2: + Table conversion for huffman decoding (wants 6 << HUFF_BIT bytes of RAM)
*/

#if defined(CONFIG_JD_DEFAULT_HUFFMAN)
#define JD_DEFAULT_HUFFMAN CONFIG_JD_DEFAULT_HUFFMAN
#else
#define JD_DEFAULT_HUFFMAN 0
#endif

/*
 * ESP32-C6/C5/C61 ROM linker scripts assign jd_prepare/jd_decomp
 * absolutely (not PROVIDE). The linker would still call ROM even when
 * this component's tjpgd.c is compiled, mixing the old ROM JDEC layout
 * with the R0.03 callback and crashing in jpeg_decode_in_cb.
 */
#define jd_prepare esp_jpeg_jd_prepare
#define jd_decomp  esp_jpeg_jd_decomp
