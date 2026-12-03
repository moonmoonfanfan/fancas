/*
 * Steer.h
 *
 *  Created on: 2026年11月30日
 *      Author: moonfan
 */

#ifndef CODE_STEER_H_
#define CODE_STEER_H_

//------------------引脚定义-----------------
#define STEER_PWM         (ATOM1_CH1_P33_9)
//------------------参数设置-----------------
#define STEER_MID               (2000)
#define STEER_MAX               (5000)
#define STEER_DEADZONE          (0.8)

extern float steer_kp;
extern float steer_kd;


void Steer_PID(float error);


#endif /* CODE_STEER_H_ */
