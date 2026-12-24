/*
 * imu.c
 *
 *  Created on: 2026Äê12ÔÂ17ÈÕ
 *      Author: XUAN
 */
#include "imu.h"

float gx=0;
float gy=0;
float gz=0;
float ax=0;
float ay=0;
float az=0;
float fx=0;
float fy=0;
float fz=0;
void imu_init()
{
    imu660ra_init();
}
void angle_get()
{
    imu660ra_get_gyro();
    imu660ra_get_acc();
    float x=0;
    float y=0;
    float z=0;

    gx=(imu660ra_gyro_x-xl)*0.01+gx;
    gy=(imu660ra_gyro_y-yl)*0.01+gy;
    gz=(imu660ra_gyro_z-zl)*0.01+gz;
    ay=atan2f(imu660ra_acc_z,-imu660ra_acc_x)*180.0f/3.1415927f;
    az=atan2f(imu660ra_acc_y,-imu660ra_acc_x)*180.0f/3.1415927f;
    ax=0.0f;
    x=gx;
    y=0.90*gy+0.10*ay;
    z=0.90*gz+0.10*az;
    fx=x;
    fy=y;
    fz=z;


}
