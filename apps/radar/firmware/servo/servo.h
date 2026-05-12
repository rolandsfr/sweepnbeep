#pragma once

#include "driver/mcpwm_types.h"
#include <stdint.h>

#define SERVO_GPIO 13

typedef struct {
  mcpwm_timer_handle_t timer;
  mcpwm_oper_handle_t oper;
  mcpwm_cmpr_handle_t cmpr;
  mcpwm_gen_handle_t gen;
} mcpwm_handle_t;

/** Monotonic sweep timeline; pass to each `servo_sweep_tick`. */
typedef struct {
  uint64_t start_us;
} servo_sweep_ctx_t;

#define MOTOR_ANGLE_RANGE_MD 180000
#define MOTOR_PW_MAX_US 2500
#define MOTOR_PW_MIN_US 500

/** Initialize the MCPWM peripheral. */
void init_mcpwm(mcpwm_handle_t *mcpwm);

/** Setup the MCPWM peripheral. */
void setup_mcpwm(mcpwm_handle_t *mcpwm);

/** Set the servo angle. */
void servo_set_angle(mcpwm_handle_t *mcpwm, int32_t md);

/** Set the servo to home position. */
void servo_set_home(mcpwm_handle_t *mcpwm);

/** Run servo continuously back and forth. */
void run_servo(mcpwm_handle_t *mcpwm);