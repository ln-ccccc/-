#ifndef CONTROL_LOGIC_H
#define CONTROL_LOGIC_H

#include <stdbool.h>
#include <stdint.h>

typedef enum
{
    CONTROL_MOTOR_STOP = 0,
    CONTROL_MOTOR_EXTEND = 1,
    CONTROL_MOTOR_RETRACT = -1,
} control_motor_state_t;

control_motor_state_t control_logic_decide_motor_state(uint8_t temperature, uint8_t humidity, control_motor_state_t fallback_state);
int32_t control_logic_motor_state_to_datapoint(control_motor_state_t state);

#endif
