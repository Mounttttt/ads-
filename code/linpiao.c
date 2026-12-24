/*
 * linpiao.c
 *
 *  Created on: 2026Äê12ÔÂ22ÈÕ
 *      Author: XUAN
 */
#include"linpiao.h"
float xl;
float yl;
float zl;
void lingpiao_init()
{
    system_delay_ms(200);

    float sumx=0;
    float sumy=0;
    float sumz=0;
    const float sample=500;
    for(int i=0;i<sample;i++)
    {
        imu660ra_get_gyro();
        sumx+=imu660ra_gyro_x;
        sumy+=imu660ra_gyro_y;
        sumz+=imu660ra_gyro_z;

        system_delay_ms(2);
    }
    xl=sumx/sample;
    yl=sumy/sample;
    zl=sumz/sample;
}


