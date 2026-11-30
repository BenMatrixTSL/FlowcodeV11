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
