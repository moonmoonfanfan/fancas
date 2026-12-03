/*
 * Motor.c
 *
 *  Created on: 2026年11月30日
 *      Author: moonfan
 */

#include "Motor.h"
#include "zf_common_headfile.h"

//------------------------------变量------------------------------------
static float Aspeed=0.0f;
static float Tspeed;

static float error=0.0f;
static float last_error=0.0f;

static float integral=0.0f;

float motor_kp=10.0f;
float motor_ki=0.5f;
float motor_kd=0.0f;

//--------------------------------------------------------------------------
//函数简介 设置目标速度
//--------------------------------------------------------------------------
void Motor_Target_Speed(float target){
    Tspeed=target;
}
//--------------------------------------------------------------------------
//函数简介 获得真实速度
//--------------------------------------------------------------------------
float Motor_Get_Speed(void){
    return Aspeed;
}

//--------------------------------------------------------------------------
//函数简介 PID
//--------------------------------------------------------------------------
void Motor_PID(void){
    int16 lspeed=0;
    int16 rspeed=0;
    lspeed = encoder_get_count(TIM4_ENCODER);
    rspeed = encoder_get_count(TIM5_ENCODER);           //TIM5-dir
    encoder_clear_count(TIM4_ENCODER);
    encoder_clear_count(TIM5_ENCODER);

    float lf_aver=0.0f;
    lf_aver=(abs(lspeed)+abs(rspeed))/2.0f;
    Aspeed=lf_aver*CONVERSION;                                //0.05f

    error=Tspeed-Aspeed;                                 //差值

    float p_out;
    p_out=error*motor_kp;

    integral+=error;
    float i_out;
    if (integral>5000) integral=5000;
    if (integral<-5000) integral=-5000;
    i_out=integral*motor_ki;

    float d_out;
    d_out=(error-last_error)*motor_kd;
    last_error=error;

    float pid_out;
    pid_out=p_out+i_out+d_out;
    if (pid_out>PWM_DUTY_MAX) pid_out=PWM_DUTY_MAX;
    if (pid_out<0) pid_out=0;

    if (Tspeed>SPEED_DEADZONE){
        gpio_set_level(dirl,1);
        gpio_set_level(dirr,1);
        pwm_set_duty(pwml, pid_out);
        pwm_set_duty(pwmr, pid_out);
    }else{
        pwm_set_duty(pwml, 0);
        pwm_set_duty(pwmr, 0);
    }
}
