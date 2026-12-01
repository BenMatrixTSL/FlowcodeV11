# CRC: 0796FC1E6A776AF9156B257209C35258BD4A2ACC4C1A0BB0F006331F8177E9EEDBE2313DD06FE497601C39602E4171B28ACEF66DCC7A44A61489C7817E7851A4940242AD46292D7C79961223AA0CEB42BC9901719736B058ECAD152C5A66A763E1AAA3F9717AFC52EAF54DB39CA65553D40765EF942CB299A9B11F738DF98E15EC733E07C7406E5BF89688B2E5E65BF91F7CF4AA304049B658C4E1EBB6455AC3BF387FDE99E6E90B0E144C7A95124E7DDD5DB053FF21C83451ECFF0DB43B6842AD55036BED87561941C787FEAD69AA93D94B82C5D3428707B336624570959261597F230416F1FFD50140A8E22E550CE8418826BEF59CE1B9
# REVISION: 2.0
# GUID: 70BB2DBD-96BF-447F-A23A-4AD4D80D4DB8
# DATE: 01\12\2026
# DIR: FCD\ESP\Batch\components\FLOWCODE_README.txt
Optional ESP-IDF components bundled with Flowcode
=================================================

These folders are NOT added to every ESP build. esp32_build.bat copies them into
<build dir>\components\ only when the generated C code contains a marker define.

Marker                     Components copied
-------------------------  ------------------------------
FC_USES_ESP32_CAMERA       esp32-camera, esp_jpeg


esp32-camera
------------
Source   : https://github.com/espressif/esp32-camera  (tag v2.2.0)
Licence  : Apache-2.0 (see esp32-camera\LICENSE)
Requires : ESP-IDF >= 5.1, targets esp32 / esp32s2 / esp32s3
           (on other targets only the image conversion sources are built)
Removed  : examples\, test\, .git*, library.json, pre-commit/codespell configs
Flowcode patches:
  1. idf_component.yml renamed to idf_component.yml.orig so the IDF Component
     Manager does not try to download dependencies (offline / classroom builds).
  2. CMakeLists.txt: "set(req driver)" -> "set(req driver esp_jpeg)" because the
     esp_jpeg dependency was previously injected by idf_component.yml.

esp_jpeg
--------
Source   : https://components.espressif.com/components/espressif/esp_jpeg (v1.3.2)
Licence  : Apache-2.0 (see esp_jpeg\LICENSE); tjpgd is under its own BSD-style licence
Removed  : examples\, test_apps\, .build-test-rules.yml
Flowcode patches:
  1. idf_component.yml renamed to idf_component.yml.orig (see above).

Updating
--------
Replace the folder with the new release, re-apply the patches above, and check that
esp32-camera's idf_component.yml.orig does not list any new dependencies. Any new
dependency must also be bundled here and added to esp32-camera's REQUIRES.
