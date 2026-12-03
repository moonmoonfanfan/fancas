/*
 * Steer.c
 *
 *  Created on: 2026年11月30日
 *      Author: moonfan
 */

#include "Steer.h"
#include "Gyro.h"
#include "zf_common_headfile.h"     //camera.h

//---------------变量设置------------------------
float steer_kp=1.0f;
float steer_kd=5.0f;

//----------------------------------------------
//函数简介 舵机PID
//----------------------------------------------
void Steer_PID(float error){
    float p_out,d_out,pid_out;

    if (error>-STEER_DEADZONE && error<STEER_DEADZONE) error=0;

    p_out=steer_kp*error;

    d_out=steer_kd*gyro_z;

    pid_out=p_out+d_out;
    //限幅（正负）
    if (pid_out>STEER_MAX) pid_out=STEER_MAX;
    if (pid_out<-STEER_MAX) pid_out=-STEER_MAX;

    int steer_pwm;
    steer_pwm=STEER_MID+(int)pid_out;
    pwm_set_duty(STEER_PWM, steer_pwm);
}
