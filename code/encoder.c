/*
 * encoder.c
 *
 *  Created on: 2026Äê12ÔÂ15ÈÕ
 *      Author: XUAN
 */
#include"encoder.h"
motor_contain motorl;
motor_contain motorr;
void encoder_init()
{
    encoder_dir_init(TIM4_ENCODER,TIM4_ENCODER_CH1_P02_8,TIM4_ENCODER_CH2_P00_9);
    encoder_dir_init(TIM2_ENCODER,TIM2_ENCODER_CH2_P33_6,TIM2_ENCODER_CH1_P33_7);
}
void encoder_get()
{
       motorl.raw=encoder_get_count(TIM4_ENCODER);
       motorl.speed=-motorl.speed*0.2-motorl.raw*0.8;
       motorl.total+=motorl.raw;
       encoder_clear_count(TIM4_ENCODER);

       motorr.raw=-encoder_get_count(TIM2_ENCODER);
       motorr.speed=-motorr.speed*0.2-motorr.raw*0.8;
       motorr.total+=motorr.raw;
       encoder_clear_count(TIM2_ENCODER);


}

