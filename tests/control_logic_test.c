#include <assert.h>
#include "Logic/control_logic.h"

static void test_extend_conditions(void)
{
    assert(control_logic_decide_motor_state(22, 60, CONTROL_MOTOR_STOP) == CONTROL_MOTOR_EXTEND);
    assert(control_logic_decide_motor_state(18, 45, CONTROL_MOTOR_STOP) == CONTROL_MOTOR_EXTEND);
    assert(control_logic_decide_motor_state(23, 10, CONTROL_MOTOR_RETRACT) == CONTROL_MOTOR_EXTEND);
}

static void test_retract_conditions(void)
{
    assert(control_logic_decide_motor_state(20, 50, CONTROL_MOTOR_STOP) == CONTROL_MOTOR_RETRACT);
    assert(control_logic_decide_motor_state(19, 55, CONTROL_MOTOR_EXTEND) == CONTROL_MOTOR_RETRACT);
}

static void test_hold_zone(void)
{
    assert(control_logic_decide_motor_state(21, 46, CONTROL_MOTOR_EXTEND) == CONTROL_MOTOR_EXTEND);
    assert(control_logic_decide_motor_state(21, 46, CONTROL_MOTOR_RETRACT) == CONTROL_MOTOR_RETRACT);
    assert(control_logic_decide_motor_state(21, 46, CONTROL_MOTOR_STOP) == CONTROL_MOTOR_STOP);
}

static void test_datapoint_mapping(void)
{
    assert(control_logic_motor_state_to_datapoint(CONTROL_MOTOR_EXTEND) == 5);
    assert(control_logic_motor_state_to_datapoint(CONTROL_MOTOR_RETRACT) == -5);
    assert(control_logic_motor_state_to_datapoint(CONTROL_MOTOR_STOP) == 0);
}

int main(void)
{
    test_extend_conditions();
    test_retract_conditions();
    test_hold_zone();
    test_datapoint_mapping();
    return 0;
}
