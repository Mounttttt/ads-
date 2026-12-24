/*********************************************************************************************************************
* TC264 Opensourec Library 即（TC264 开源库）是一个基于官方 SDK 接口的第三方开源库
* Copyright (c) 2022 SEEKFREE 逐飞科技
*
* 本文件是 TC264 开源库的一部分
*
* TC264 开源库 是免费软件
* 您可以根据自由软件基金会发布的 GPL（GNU General Public License，即 GNU通用公共许可证）的条款
* 即 GPL 的第3版（即 GPL3.0）或（您选择的）任何后来的版本，重新发布和/或修改它
*
* 本开源库的发布是希望它能发挥作用，但并未对其作任何的保证
* 甚至没有隐含的适销性或适合特定用途的保证
* 更多细节请参见 GPL
*
* 您应该在收到本开源库的同时收到一份 GPL 的副本
* 如果没有，请参阅<https://www.gnu.org/licenses/>
*
* 额外注明：
* 本开源库使用 GPL3.0 开源许可证协议 以上许可申明为译文版本
* 许可申明英文版在 libraries/doc 文件夹下的 GPL3_permission_statement.txt 文件中
* 许可证副本在 libraries 文件夹下 即该文件夹下的 LICENSE 文件
* 欢迎各位使用并传播本程序 但修改内容时必须保留逐飞科技的版权声明（即本声明）
*
* 文件名称          cpu0_main
* 公司名称          成都逐飞科技有限公司
* 版本信息          查看 libraries/doc 文件夹内 version 文件 版本说明
* 开发环境          ADS v1.10.2
* 适用平台          TC264D
* 店铺链接          https://seekfree.taobao.com/
*
* 修改记录
* 日期              作者                备注
* 2022-09-15       pudding            first version
********************************************************************************************************************/
#include "zf_common_headfile.h"
#pragma section all "cpu0_dsram"
// 将本语句与#pragma section all restore语句之间的全局变量都放在CPU0的RAM中

// 本例程是开源库空工程 可用作移植或者测试各类内外设
// 本例程是开源库空工程 可用作移植或者测试各类内外设
// 本例程是开源库空工程 可用作移植或者测试各类内外设

// **************************** 代码区域 ****************************
int core0_main(void)
{
    clock_init();                   // 获取时钟频率<务必保留>
    debug_init();                   // 初始化默认调试串口
    // 此处编写用户代码 例如外设初始化代码等

    imu_init();//陀螺仪初始化
    lingpiao_init();//和陀螺仪配套的，一定要写在陀螺仪初始化后面
    angle_get();//获取角度，写在上面两个后面，顺序不能改
    motor_init();//电机初始化
    pid_init(&pid_angle,0,0.8,0.7);//角度pid初始化
    set_sp(&pid_angle,fx);//设置角度pid初始目标值
    pid_init(&pidl_speed,0.7,0.7,0.5);//左电机pid初始化
    set_sp(&pidl_speed,0);
    pid_init(&pidr_speed,0.7,0.7,0.5);//右电机pid初始化
    set_sp(&pidr_speed,0);

    seekfree_assistant_oscilloscope_struct aaa;
    encoder_init();//编码器初始化
    system_delay_ms(500);
    pit_init( CCU60_CH0,10000);//定时器开启
    // 此处编写用户代码 例如外设初始化代码等
    cpu_wait_event_ready();         // 等待所有核心初始化完毕
    while (TRUE)
    {
        // 此处编写需要循环执行的代码
//这些printf是我用来查看数据返回值是否有误的，不影响车的运行
      // printf("%d,%d,%d,%d\n",(int)motorl.speed,(int)pidl_speed.sp,(int)motorr.speed,(int)pidr_speed.sp);
       // printf("%f,%f,%f\n",fx,fy,fz);//最终返回值
       //printf("%f,%f,%f\n",xl,yl,zl);//零漂值
         //printf("%f,%f\n",pid_angle.err,pid_angle.co);
       // printf("gyro: %d, %d, %d\r\n", imu660ra_gyro_x, imu660ra_gyro_y, imu660ra_gyro_z);//原始值
      // printf("acc: %d,%d,%d\r\n", imu660ra_acc_x, imu660ra_acc_y, imu660ra_acc_z);
     //   seekfree_assistant_oscilloscope_config(&aaa,4);//将图像发送到逐飞助手，和printf的作用一样，无需理会，觉得乱可以删掉
       // seekfree_assistant_oscilloscope_send(&aaa);
        // 此处编写需要循环执行的代码
    }
}

#pragma section all restore
// **************************** 代码区域 ****************************
