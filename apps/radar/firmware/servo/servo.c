#include "servo.h"
#include "driver/mcpwm_cmpr.h"
#include "driver/mcpwm_gen.h"
#include "driver/mcpwm_oper.h"
#include "driver/mcpwm_timer.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <stdint.h>

/* Map millidegrees to pulse width in microseconds. */
static uint32_t md_to_pulse_us(int32_t md) {
  if (md < -90000) {
    md = -90000;
  }
  if (md > 90000) {
    md = 90000;
  }
  int64_t t = (int64_t)md + 90000;
  int64_t pw_us = MOTOR_PW_MIN_US +
                  t * ((int64_t)MOTOR_PW_MAX_US - (int64_t)MOTOR_PW_MIN_US) /
                      MOTOR_ANGLE_RANGE_MD;
  return (uint32_t)pw_us;
}

void init_mcpwm(mcpwm_handle_t *mcpwm) {
  /**  ----- Setup timer ----- */

  ESP_ERROR_CHECK(mcpwm_new_timer(
      &(mcpwm_timer_config_t){
          .group_id = 0, // TODO: use group_id from config
          .clk_src = MCPWM_TIMER_CLK_SRC_DEFAULT,
          .resolution_hz = 1000000, // TODO: use resolution from config
          .period_ticks = 20000,    // TODO: use period from config
          .count_mode =
              MCPWM_TIMER_COUNT_MODE_UP, // TODO: use count_mode from config
      },
      &mcpwm->timer));

  /**  ----- Setup operator ----- */

  ESP_ERROR_CHECK(mcpwm_new_operator(&(mcpwm_operator_config_t){.group_id = 0},
                                     &mcpwm->oper));
  ESP_ERROR_CHECK(mcpwm_operator_connect_timer(mcpwm->oper, mcpwm->timer));

  /**  ----- Setup comparator ----- */

  ESP_ERROR_CHECK(mcpwm_new_comparator(
      mcpwm->oper,
      &(mcpwm_comparator_config_t){.flags.update_cmp_on_tez = true},
      &mcpwm->cmpr));

  /**  ----- Setup generator ----- */

  ESP_ERROR_CHECK(mcpwm_new_generator(
      mcpwm->oper, &(mcpwm_generator_config_t){.gen_gpio_num = SERVO_GPIO},
      &mcpwm->gen));
}

void setup_mcpwm(mcpwm_handle_t *mcpwm) {
  ESP_ERROR_CHECK(
      mcpwm_comparator_set_compare_value(mcpwm->cmpr, md_to_pulse_us(-90000)));

  // after each period, set the generator to high
  ESP_ERROR_CHECK(mcpwm_generator_set_action_on_timer_event(
      mcpwm->gen, MCPWM_GEN_TIMER_EVENT_ACTION(MCPWM_TIMER_DIRECTION_UP,
                                               MCPWM_TIMER_EVENT_EMPTY,
                                               MCPWM_GEN_ACTION_HIGH)));

  // when the comparator is reached, set the generator low
  ESP_ERROR_CHECK(mcpwm_generator_set_action_on_compare_event(
      mcpwm->gen,
      MCPWM_GEN_COMPARE_EVENT_ACTION(MCPWM_TIMER_DIRECTION_UP, mcpwm->cmpr,
                                     MCPWM_GEN_ACTION_LOW)));
  // start the timer
  ESP_ERROR_CHECK(mcpwm_timer_enable(mcpwm->timer));
  ESP_ERROR_CHECK(
      mcpwm_timer_start_stop(mcpwm->timer, MCPWM_TIMER_START_NO_STOP));
}

void servo_set_home(mcpwm_handle_t *mcpwm) {
  ESP_ERROR_CHECK(
      mcpwm_comparator_set_compare_value(mcpwm->cmpr, md_to_pulse_us(-90000)));
}

void servo_set_angle(mcpwm_handle_t *mcpwm, int32_t md) {
  ESP_ERROR_CHECK(
      mcpwm_comparator_set_compare_value(mcpwm->cmpr, md_to_pulse_us(md)));
}

void run_servo(mcpwm_handle_t *mcpwm) {

  /*
   * Each cycle is a full mechanical sweep: hold at -90°, ramp the full span to
   * +90°, hold, ramp the full span back (standard hobby servos are ~180°, not
   * continuous 360° rotation).
   */
  const int32_t lo_md = -90000;
  const int32_t hi_md = 90000;
  const int64_t span_md = (int64_t)hi_md - (int64_t)lo_md; /* 180000 */
  const uint64_t settle_us = 100000ULL;
  const uint64_t sweep_us = 4000000ULL;
  const uint64_t period_us = 2 * (settle_us + sweep_us);

  uint64_t start_us = (uint64_t)esp_timer_get_time();

  while (1) {
    // time passed since next cycle starts
    uint64_t t = ((uint64_t)esp_timer_get_time() - start_us) % period_us;
    int32_t md;

    // settle at -90°
    if (t < settle_us) {
      md = lo_md;
    } else if (t < settle_us + sweep_us) {
      // sweep from -90° to +90°
      uint64_t sweep_progress_us = t - settle_us; /* sweep progress (us) */
      md =
          lo_md + (int32_t)((sweep_progress_us * (uint64_t)span_md) / sweep_us);
    } else if (t < settle_us + sweep_us + settle_us) {
      // settle at +90°
      md = hi_md;
    } else {
      // sweep from +90° to -90°
      uint64_t sweep_progress_us = t - (settle_us + sweep_us + settle_us);
      md =
          hi_md - (int32_t)((sweep_progress_us * (uint64_t)span_md) / sweep_us);
    }
    ESP_ERROR_CHECK(mcpwm_comparator_set_compare_value(mcpwm->cmpr, md_to_pulse_us(md)));
    vTaskDelay(pdMS_TO_TICKS(1));
  }
}
