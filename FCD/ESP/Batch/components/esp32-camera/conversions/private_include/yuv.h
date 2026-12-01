// CRC: 0796FC1E6A776AF9156B257209C35258BD4A2ACC4C1A0BB0F006331F8177E9EEDBE2313DD06FE497601C39602E4171B231D0BEA20BB9E6DFE2B25F5791C02C778C6B4B7BFA03757448D39E9F8C3C86EA049D8323D2CF410F845790C715CBB04BC7075ABEE8A3E88C0CF191FBEAC02BA9181A39E40C3F93FC4909FE8F94AF945D9613764BA006959E336AA28A39E9876DE1AAA3F9717AFC52EAF54DB39CA65553D40765EF942CB299A9B11F738DF98E15702670C0F2B3CEB034953BA0B153320890AD318FC58CCC8581C3B2E811D91E18EE89D4513CDA3924833B8790446DFD34D69C2673C1C9839905E053A24BFFD0A08EFAE98E04C88DF4427577829992AAE27D72838F57DFFDF6549D34A0D5AD11F36E53BFAD9C463992E7148200716EF089E6B92994AF6D92997BE859FCFFBFD79E33DBA559DB338738
// REVISION: 3.0
// GUID: B033B82C-0C9A-4BF8-91AD-5E9541A06729
// DATE: 01\12\2026
// DIR: FCD\ESP\Batch\components\esp32-camera\conversions\private_include\yuv.h
// Copyright 2015-2016 Espressif Systems (Shanghai) PTE LTD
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
#ifndef _CONVERSIONS_YUV_H_
#define _CONVERSIONS_YUV_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

void yuv2rgb(uint8_t y, uint8_t u, uint8_t v, uint8_t *r, uint8_t *g, uint8_t *b);

#ifdef __cplusplus
}
#endif

#endif /* _CONVERSIONS_YUV_H_ */


