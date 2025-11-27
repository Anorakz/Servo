#include "ti/devices/msp/m0p/mspm0g350x.h"
#include "ti_msp_dl_config.h"
#include "ti/system/Other.h"
#include "ti/hardware/VOFA.h"

void Servo_SetAngle_Roll(float Angle)
{
    uint16_t Temp = (uint16_t)((Roll_Start-Angle) / 270 * 1999 + 500);
    DL_TimerG_setCaptureCompareValue(Servo_Roll_INST,Temp,GPIO_Servo_Roll_C0_IDX);
}

void Gimbal_Set_y(double y)
{
	Servo_SetAngle_Roll(Tran(y-13.26)*57.3);
}

void Servo_SetSpeed_Yaw(float Speed)
{
    if (Speed < 0) // 设置正转的速度值
    {
        uint16_t Temp = (uint16_t)clamp((Speed*-1),0,900);
        DL_GPIO_setPins(Servo_Yaw_GPIO_PORT, Servo_Yaw_GPIO_PIN_0_PIN);
        DL_GPIO_clearPins(Servo_Yaw_GPIO_PORT, Servo_Yaw_GPIO_PIN_1_PIN);
        DL_TimerG_setCaptureCompareValue(Servo_Yaw_INST,Temp,GPIO_Servo_Yaw_C1_IDX);
    }
    else if (Speed == 0) // 设置电机停止
    {
        DL_GPIO_setPins(Servo_Yaw_GPIO_PORT, Servo_Yaw_GPIO_PIN_0_PIN);
        DL_GPIO_setPins(Servo_Yaw_GPIO_PORT, Servo_Yaw_GPIO_PIN_1_PIN);
        DL_TimerG_setCaptureCompareValue(Servo_Yaw_INST,0,GPIO_Servo_Yaw_C1_IDX);
    }
    else // 设置反转的速度值
    {
        uint16_t Temp = (uint16_t)clamp((Speed),0,900);
        DL_GPIO_setPins(Servo_Yaw_GPIO_PORT, Servo_Yaw_GPIO_PIN_1_PIN);
        DL_GPIO_clearPins(Servo_Yaw_GPIO_PORT, Servo_Yaw_GPIO_PIN_0_PIN);
        DL_TimerG_setCaptureCompareValue(Servo_Yaw_INST,Temp,GPIO_Servo_Yaw_C1_IDX);
    }

}

// void Gimbal_Set_y(double y)
// {
// 	Servo_SetAngle_Roll(Tran(y-13.26)*57.3);
// }