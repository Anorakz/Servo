#include "ti/System/PID.h"
#include "ti/System/Other.h"

float dt = 0.02;
PID_TypeDef YPID;
PID_TypeDef XPID;

// PID 初始化
void PID_Init(PID_TypeDef *pid, float Kp, float Ki, float Kd)
{
    pid->Kp = Kp;
    pid->Ki = Ki;
    pid->Kd = Kd;
    pid->setpoint = 0.0f;
    pid->integral = 0.0f;
    pid->prev_error = 0.0f;
    pid->output = 0.0f;
	pid->prev_measurement = 0.0f;
}

float PIDupdate(PID_TypeDef *pid, float Speed)
{
    float error = pid->setpoint - Speed; // 计算误差
    if (error >= 180) {
        error -= 180;
    }
    else if(error <= -180){
        error += 180;
    }
    // 更新积分项
	pid->integral += error * dt;
	// 积分限幅（基于输出限幅）
	float Ki_integral = pid->Ki * pid->integral;
	Ki_integral = clamp(Ki_integral, -100.0, 100.0);
	float derivative = (error - pid->prev_error) / dt;
    pid->output = (pid->Kp * error) + Ki_integral + (pid->Kd * derivative); // 计算输出
	// 输出限幅
    pid->output = clamp(pid->output, -900.0, 900.0);
	// 积分抗饱和
    if ((pid->output >= 700.0 && error > 0) || (pid->output <= -700.0 && error < 0)) 
	{
        pid->integral -= error * dt; // 避免积分累积
    }
	pid->prev_error = error; // 更新上一次误差
    return pid->output;
}