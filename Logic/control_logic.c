#include "control_logic.h"

#define TEMP_EXTEND_THRESHOLD      22
#define TEMP_RETRACT_THRESHOLD     20
#define HUMIDITY_EXTEND_THRESHOLD  45
#define HUMIDITY_RETRACT_THRESHOLD 50
#define MOTOR_EXTEND_LEVEL          5
#define MOTOR_RETRACT_LEVEL        (-5)

control_motor_state_t control_logic_decide_motor_state(uint8_t temperature, uint8_t humidity, control_motor_state_t fallback_state)
{
    if((temperature >= TEMP_EXTEND_THRESHOLD) || (humidity <= HUMIDITY_EXTEND_THRESHOLD))
    {
        return CONTROL_MOTOR_EXTEND;
    }

    if((temperature <= TEMP_RETRACT_THRESHOLD) && (humidity >= HUMIDITY_RETRACT_THRESHOLD))
    {
        return CONTROL_MOTOR_RETRACT;
    }

    return fallback_state;
}

int32_t control_logic_motor_state_to_datapoint(control_motor_state_t state)
{
    if(state == CONTROL_MOTOR_EXTEND)
    {
        return MOTOR_EXTEND_LEVEL;
    }

    if(state == CONTROL_MOTOR_RETRACT)
    {
        return MOTOR_RETRACT_LEVEL;
    }

    return 0;
}
