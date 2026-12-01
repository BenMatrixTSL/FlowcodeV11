// CRC: 56ACC9821434AD1AE7DB748CB428C8DFA1B25F92F1330BD0C1A856953C471712387B87F8CCC9E36A656AAF3222A38D93DEF2DA56A58A19DA5D67D26009394A54E1AAA3F9717AFC52EAF54DB39CA65553D40765EF942CB299A9B11F738DF98E155F84885376E98F8507258ECE29954A3FEC7801C03F0B83B8B064A800A217F068059C91327E5F2265E376698AF077B17D006B718AE9258C5120472EED6DDCDFC0F11E20E837D44515240FD6249E4BFE1E2C2D21A7CF10EADA549D34A0D5AD11F333F8780FD013DC0724E8083EEE0AD2B1739C62385794CB9AFFF40AFCB70232C7C058EE1ADCF61339
// REVISION: 3.0
// GUID: 658D53F0-9ACD-44FF-A747-EF996A556ADB
// DATE: 01\12\2026
// DIR: FCD\RE\inc\cmsis\cmsis_version.h
/**************************************************************************//**
 * @file     cmsis_version.h
 * @brief    CMSIS Core(M) Version definitions
 * @version  V5.0.2
 * @date     19. April 2017
 ******************************************************************************/
/*
 * Copyright (c) 2009-2017 ARM Limited. All rights reserved.
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed under the Apache License, Version 2.0 (the License); you may
 * not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an AS IS BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#if   defined ( __ICCARM__ )
  #pragma system_include         /* treat file as system include file for MISRA check */
#elif defined (__clang__)
  #pragma clang system_header   /* treat file as system include file */
#endif

#ifndef __CMSIS_VERSION_H
#define __CMSIS_VERSION_H

/*  CMSIS Version definitions */
#define __CM_CMSIS_VERSION_MAIN  ( 5U)                                      /*!< [31:16] CMSIS Core(M) main version */
#define __CM_CMSIS_VERSION_SUB   ( 1U)                                      /*!< [15:0]  CMSIS Core(M) sub version */
#define __CM_CMSIS_VERSION       ((__CM_CMSIS_VERSION_MAIN << 16U) | \
                                   __CM_CMSIS_VERSION_SUB           )       /*!< CMSIS Core(M) version number */
#endif


