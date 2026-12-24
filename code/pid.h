/*
 * pid.h
 *
 *  Created on: 2026年12月15日
 *      Author: XUAN
 */

#ifndef CODE_PID_H_
#define CODE_PID_H_

#include "zf_common_headfile.h"
typedef struct
{
        float Kp;
        float Ki;
        float Kd;
        float err;
        float sp;
        float cop;
        float coi;
        float cod;
        float co;
        uint64_t time;
        float intk;   //积分值
        float det;  //微分值
        float err_k_1; //k-1时的误差
        float intk_k_1; //k-1时的积分
        float det_k_1;  //k-1时的微分
        float limitd;
        float limiti;



}pid_struct;

void pid_init(pid_struct*pid,float Kp,float Ki,float Kd) ;
float pid_compute(pid_struct*pid,float fb);
void set_sp(pid_struct*pid,float sp);
extern pid_struct pidl_speed;
extern pid_struct pidr_speed;
extern pid_struct pid_angle;
extern float base_speed;
void reflectl(float co);
void reflectr(float co);
#endif /* CODE_PID_H_ */
