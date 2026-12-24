/*
 * pid.c
 *
 *  Created on: 2026年12月15日
 *      Author: XUAN
 */


#include "pid.h"
void pid_init(pid_struct*pid,float Kp,float Ki,float Kd)  ///初始化pid
{

    pid->Kp=Kp;
    pid->Kd=Kd;
    pid->Ki=Ki;
    pid->err=0;
    pid->sp=0;
    pid->cop=0;
    pid->coi=0;
    pid->cod=0;
    pid->time=0;
    pid->intk=0;
    pid->det=0;
    pid->err_k_1=0;
    pid->intk_k_1=0;
    pid->det_k_1=0;
    if(pid->Kd!=0)
    {
    pid->limitd=8000.0f/Kd;
    }
    else
    {
        pid->limitd=1e6f;
    }
    pid->limiti=3000.0f/pid->Ki;
}
float pid_compute(pid_struct*pid,float fb)
{
    uint64_t nowtime=system_getval_us();
    float delta=(float)(nowtime-pid->time)*1e-6f;
    if(delta<1e-4f)
    {
        delta=1e-4f;
    }
    if(delta>0.05f)
    {
        delta=0.05f;
    }
    pid->err=pid->sp-fb;
    pid->intk=pid->intk_k_1+(pid->err+pid->err_k_1)*0.5*delta;
    pid->det=(pid->err-pid->err_k_1)/delta;
    if(pid->det>pid->limitd)
        {
            pid->det=pid->limitd;
        }
    if(pid->det<-pid->limitd)
        {
            pid->det=-pid->limitd;
        }
    if(pid->intk>pid->limiti)
    {
        pid->intk=pid->limiti;
    }
    if(pid->intk<-pid->limiti)
        {
            pid->intk=-pid->limiti;
        }
    pid->cop=pid->Kp*pid->err;
    pid->coi=pid->Ki*pid->intk;
    pid->cod=pid->Kd*pid->det;
    pid->err_k_1=pid->err;
    pid->intk_k_1=pid->intk;
    pid->det_k_1=pid->det;
    pid->time=nowtime;
    pid->co=pid->cop+pid->coi+pid->cod;
    if(pid->co>10000.0f)
    {
        pid->co=10000.0f;
    }
    if(pid->co<-10000.0f)
        {
            pid->co=-10000.0f;
        }
    return pid->co;

}
void reflectl(float co)
{
    if(co>0)
    {
    gpio_set_level(motorl_ph,1);
    pwm_set_duty(motorl_en,co);
    }
    else
    {
    gpio_set_level(motorl_ph,0);
    pwm_set_duty(motorl_en,-co);
    }
}
void set_sp(pid_struct*pid,float sp)  //设定目标值
{
    pid->sp=sp;
}
void reflectr(float co)
{
    if(co>0)
    {
    gpio_set_level(motorr_ph,0);
    pwm_set_duty(motorr_en,co);
    }
    else
    {
    gpio_set_level(motorr_ph,1);
    pwm_set_duty(motorr_en,-co);
    }
}
