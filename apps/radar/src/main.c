#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "servo.h"

void app_main(void) {
  mcpwm_handle_t mcpwm = {0};

  init_mcpwm(&mcpwm);
  setup_mcpwm(&mcpwm);

  servo_set_home(&mcpwm);
  vTaskDelay(pdMS_TO_TICKS(700));

  run_servo(&mcpwm);
}
