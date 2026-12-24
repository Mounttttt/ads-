/*
 * motor.c
 *
 *  Created on: 2026Äê12ÔÂ15ÈÕ
 *      Author: XUAN
 */

#include "motor.h"

void motor_init()
{
    gpio_init(motorl_ph,GPO,0,GPO_PUSH_PULL);
    pwm_init(motorl_en,1000,0);
    gpio_init(motorr_ph,GPO,0,GPO_PUSH_PULL);
    pwm_init(motorr_en,1000,0);
}
