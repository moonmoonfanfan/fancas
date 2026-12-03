/*
 * Motor.h
 *
 *  Created on: 2026年11月30日
 *      Author: moonfan
 */

#ifndef CODE_MOTOR_H_
#define CODE_MOTOR_H_
//----------------------引脚定义---------------------------
#define dirr                     (P21_2)
#define dirl                     (P21_4)
#define pwml                     (ATOM0_CH3_P21_5)
#define pwmr                     (ATOM0_CH1_P21_3)

//----------------------变量设置---------------------------
#define SPEED_DEADZONE            (0.1f)
#define CONVERSION                (0.05f)
extern float motor_kp;
extern float motor_ki;
extern float motor_kd;

float Motor_Get_Speed(void);                 //获得真实速度
void Motor_PID(void);                        //PID
void Motor_Target_Speed(float Tspeed);       //目标速度(a/b)



#endif /* CODE_MOTOR_H_ */
