/*
 * stop.c
 *
 *  Created on: 2026Äê12ÔÂ15ÈÕ
 *      Author: XUAN
 */

#include "stop.h"
int count1=0;
void stop()
{
    count1++;
    if(count1%2!=0)
    {
        base_speed=0;
    }
    else
    {
        base_speed=100.0f;
    }
}
