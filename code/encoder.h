/*
 * encoder.h
 *
 *  Created on: 2026年12月15日
 *      Author: XUAN
 */

#ifndef CODE_ENCODER_H_
#define CODE_ENCODER_H_
#include "zf_common_headfile.h"
void encoder_init();
typedef struct
        {
    int target;
    int duty;
    float speed;
    int raw;
    int32 total;
        }motor_contain;
extern motor_contain motorl;
extern motor_contain motorr;
void encoder_get();//获取编码器的值

#endif /* CODE_ENCODER_H_ */
