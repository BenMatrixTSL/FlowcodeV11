# CRC: 0796FC1E6A776AF9156B257209C35258BD4A2ACC4C1A0BB0F006331F8177E9EEDBE2313DD06FE497601C39602E4171B231D0BEA20BB9E6DFE2B25F5791C02C772B22F2463F4E6293F52CD883B547D70736E9B3122C1FE43808E93648B9F6BF5EBC9901719736B058ECAD152C5A66A763E1AAA3F9717AFC52EAF54DB39CA65553D40765EF942CB299A9B11F738DF98E150B65642B8FA54E70226D900E437574FA9348062847A1B6D19F3133A1B62212B748D4DCA143768D0D8DE93C15D1606564A16681A93C65CA1703A16355C217CCD70E8E87C166A6497396CA1BD940D99564670286119308502DB3366245709592611F49607B567403C2636ECA5B3D5EE188BBB732AF5F38D6AF3D04CF7CD5577C5FE9D77FAA9053C2CE
# REVISION: 3.0
# GUID: 27ECF285-A5AF-4919-A5BB-FED573814480
# DATE: 01\12\2026
# DIR: FCD\ESP\Batch\components\esp32-camera\CMakeLists.txt
# get IDF version for comparison
set(idf_version "${IDF_VERSION_MAJOR}.${IDF_VERSION_MINOR}")

set(priv_requires "")

# set conversion sources
set(srcs
  conversions/yuv.c
  conversions/to_jpg.cpp
  conversions/to_bmp.c
  conversions/jpge.cpp
  )

set(priv_include_dirs
  conversions/private_include
  )

set(include_dirs
  driver/include
  conversions/include
  )

# set driver sources only for supported platforms
if(IDF_TARGET STREQUAL "esp32" OR IDF_TARGET STREQUAL "esp32s2" OR IDF_TARGET STREQUAL "esp32s3" OR IDF_TARGET STREQUAL "esp32s31")
  list(APPEND srcs
    driver/esp_camera.c
    driver/esp_camera_af.c
    driver/cam_hal.c
    driver/sensor.c
    sensors/ov2640.c
    sensors/ov3660.c
    sensors/ov3640.c
    sensors/ov5640.c
    sensors/ov5640_af.c
    sensors/ov7725.c
    sensors/ov7670.c
    sensors/nt99141.c
    sensors/gc0308.c
    sensors/gc2145.c
    sensors/gc032a.c
    sensors/bf3005.c
    sensors/bf20a6.c
    sensors/sc101iot.c
    sensors/sc030iot.c
    sensors/sc031gs.c
    sensors/mega_ccm.c
    sensors/hm1055.c
    sensors/hm0360.c
    )

  list(APPEND priv_include_dirs
    driver/private_include
    sensors/private_include
    target/private_include
    )

  if(IDF_TARGET STREQUAL "esp32")
    list(APPEND srcs
      target/xclk.c
      target/esp32/ll_cam.c
      )
  endif()

  if(IDF_TARGET STREQUAL "esp32s2")
    list(APPEND srcs
      target/xclk.c
      target/esp32s2/ll_cam.c
      )

    list(APPEND priv_include_dirs
      target/esp32s2/private_include
      )
  endif()

  if(IDF_TARGET STREQUAL "esp32s3")
    list(APPEND srcs
      target/esp32s3/ll_cam.c
      )
  endif()

  if(IDF_TARGET STREQUAL "esp32s31")
    list(APPEND srcs
      target/esp32s31/ll_cam.c
      )
    # hal/cam_ll.h + hal/gdma_channel.h (esp_hal_cam/esp_hal_dma),
    # esp_private/gdma.h AXI channel allocation (esp_driver_dma) and
    # esp_clk_tree_* / PERIPH_RCC_* clock handling (esp_hw_support)
    list(APPEND priv_requires esp_hal_cam esp_hal_dma esp_driver_dma esp_hw_support)
  endif()

  list(APPEND priv_requires freertos nvs_flash esp_mm)

  set(min_version_for_esp_timer "4.2")
  if (idf_version VERSION_GREATER_EQUAL min_version_for_esp_timer)
    list(APPEND priv_requires esp_timer)
  endif()

  # include the SCCB I2C driver
  # this uses either the legacy I2C API or the newer version from IDF v5.4
  # as this features a method to obtain the I2C driver from a port number
  if (idf_version VERSION_GREATER_EQUAL "5.4" AND NOT CONFIG_SCCB_HARDWARE_I2C_DRIVER_LEGACY)
    list(APPEND srcs driver/sccb-ng.c)
  else()
    list(APPEND srcs driver/sccb.c)
  endif()

endif()

set(req driver esp_jpeg)  # FLOWCODE PATCH: esp_jpeg normally added via idf_component.yml (removed for offline builds)
if (idf_version VERSION_GREATER_EQUAL "6.0")
  list(APPEND priv_requires esp_driver_gpio esp_driver_spi esp_driver_i2c)
  list(APPEND req esp_driver_ledc esp_hal_clock)
endif()

idf_component_register(
  SRCS ${srcs}
  INCLUDE_DIRS ${include_dirs}
  PRIV_INCLUDE_DIRS ${priv_include_dirs}
  REQUIRES ${req}
  PRIV_REQUIRES ${priv_requires}
)


