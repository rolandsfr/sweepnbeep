# Main app: all sources under src/ plus firmware/servo (headers live under firmware/).

FILE(GLOB_RECURSE app_sources ${CMAKE_SOURCE_DIR}/src/*.*)
set(firmware_servo_src ${CMAKE_SOURCE_DIR}/firmware/servo/servo.c)

idf_component_register(
    SRCS ${app_sources} ${firmware_servo_src}
    INCLUDE_DIRS
        "."
        "${CMAKE_SOURCE_DIR}"
        "${CMAKE_SOURCE_DIR}/firmware"
        "${CMAKE_SOURCE_DIR}/firmware/servo"
    REQUIRES esp_driver_mcpwm esp_timer freertos
)
