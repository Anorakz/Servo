#include <ti/driverlib/m0p/dl_interrupt.h>
#include "ti_msp_dl_config.h"
#include "ti/System/Delay.h"
#include "ti/Hardware/Servo.h"
#include "ti/Hardware/VOFA.h"
#include "ti/System/FILTER.h"
#include "ti/System/PID.h"
#include "ti/Hardware/MASTER.h"
#include "ti/Hardware/bsp_gyro.h"
#include "ti/Hardware/OLED.h"
#include "ti/System/Other.h"
#include "ti/Hardware/LED.h"
#include "ti/Hardware/Button.h"

//瑙勫畾椤烘椂閽堜负姝ｆ柟鍚?

uint8_t State = 0;
float Pitch = 0;

#define X_Kal 0.5
#define Y_Kal 0.5
int Runstate = 0;
float Angle_Init =  0;
float Angle_Init_RAW =  0;
float count = 0;
float x = 0;
float x_last = 0;
uint8_t CAR_Mode_3_Flag = 0;
uint8_t last_Flag = 0;
int Run_flag = 0;

void CAR_Mode_3(void);
void CAR_Mode_4(void);

int main(void)
{
    SYSCFG_DL_init();
    LED_Close();
    VOFA_Init();
    jy61pInit();
    Button_Init();
    KalmanFilter_Init(&Kal_X,0,0.010f, 0.40f);
    // PID_Init(&XPID,18,10.0,0.35);
    PID_Init(&XPID,8,10.0,0.01);
    //VOFA_Printf("Start\n");
    LED_Close();
    Servo_SetAngle_Roll(0);
    //Master_Printf("Start\n");
    Angle_Init = 0;
    Gyro_Struct *JY61P_Data = get_angle();
    Angle_Init_RAW = JY61P_Data->z;
    // uint8_t Flag = 0;
    // VOFA_Printf("\r\nJY61P 3D Attitude Measurement Sensor Start...\r\n");
    while (0) {
        // XYPacket[0] = 0;
        // XYPacket[1] = 0;
        // XYPacket[2] = 0;
        // XYPacket[3] = 0;
        // CAR_Mode_3();
        if (VOFA_GetRxFlag()) {
            x = 191-(XYPacket[0] * 100 + XYPacket[1] * 10 + XYPacket[2] + XYPacket[3] * 0.1);
            if (x >= 190) {
                if(x_last > 0){
                    Servo_SetSpeed_Yaw(-120);
                    break;
                }
                else {
                    Servo_SetSpeed_Yaw(120);
                    break;
                }
            }
            else {
                x_last = x;
            }
            XPID.setpoint = Tran(x)*57.3;
            Gyro_Struct *JY61P_Data = get_angle();
            Angle_Init = JY61P_Data->z;
            if (x < 0) Servo_SetSpeed_Yaw(120); 
            else if(x > 0) Servo_SetSpeed_Yaw(-120);
        }
        Gyro_Struct *JY61P_Data = get_angle();
        // if(JY61P_Data->z - Angle_Init < 30 && JY61P_Data->z - Angle_Init > -30)
        // {
            float Temp =PIDupdate(&XPID, JY61P_Data->z-Angle_Init);
            Servo_SetSpeed_Yaw(Temp);             
            Delay_ms(20);
        if (JY61P_Data->z-Angle_Init > XPID.setpoint - 1 && JY61P_Data->z-Angle_Init < XPID.setpoint + 1) {
            Servo_SetSpeed_Yaw(0);
        }
        // }
        // else 
        // {
        //     Servo_SetSpeed_Yaw(0);
        // }
        VOFA_Printf("%.1lf,%.1lf,%.1lf\n",XPID.setpoint - JY61P_Data->z + Angle_Init,x,Tran(x)*57.3);

        count++;
    }
    while (1) {
        while (ButtonNum == 0) 
        {
            Button_GetNum();
            switch(ButtonNum)
            {
                case 1:
                {
                    State = 1;
                    break;
                }

                case 2:
                {
                    LED_Open();
                    State = 2;
                    break;
                }

                case 3:
                {
                    State = 3;
                    break;
                }

                case 4:
                {
                    State = 4;
                    break;
                }

                case 5:
                {
                    State = 5;
                    break;
                }

                default:break;
            }
        }
        ButtonNum = 0;
        switch (State) {
            case 1: 
            {
                while (ButtonNum == 0) {
                    Button_GetNum();
                    Pitch = PitchPacket[0] * 100 + PitchPacket[1] * 10 + PitchPacket[2] + PitchPacket[3] * 0.1;
                    Servo_SetAngle_Roll(Pitch);
                    //Master_Printf("%04d",(int)(Pitch*=10));
                    Delay_ms(100);
                }
                break;
            }

            case 2:
            { 
                while (ButtonNum == 0){
                    Button_GetNum();
                    Delay_ms(100);
                }
                LED_Close();
                break;
            }

            case 3:
            { 
                XYPacket[0] = 0;
                XYPacket[1] = 0;
                XYPacket[2] = 0;
                XYPacket[3] = 0;
                Run_flag = 0;
                Gyro_Struct *JY61P_Data = get_angle();
                Angle_Init = JY61P_Data->z;
                if (Angle_Init > 10) {
                    XPID.setpoint = 10;
                }
                else if (Angle_Init < -10) {
                    XPID.setpoint = -10;
                }
                while (ButtonNum == 0){
                    CAR_Mode_3();
                    Button_GetNum();
                }
                LED_Close();
                break;
            }

            case 4:
            {
                LED_Open();
                while (ButtonNum == 0){
                    CAR_Mode_4();
                    Button_GetNum();
                    Delay_ms(100);
                }
                break;
            }

            case 5:
            {
                while (ButtonNum == 0){
                    Button_GetNum();
                    Delay_ms(100);
                }
                break;
            }
            default:break;
        }
        
    }
}


// OLED_Refresh();
// OLED_ShowNum(0,0,Flag,4,16,1);//鏄剧ずASCII瀛楃
/*璋冭瘯鑸垫満浠ｇ爜
    // for (int i = 0; i <= 270; i++) {
    //     Servo_SetAngle_Pitch(i);
    //     Delay_ms(50);
    // }
    Servo_SetAngle_Yaw(45);


*/
void CAR_Mode_3(void)
{
    while (CAR_Mode_3_Flag == 0) {
        Gyro_Struct *JY61P_Data = get_angle();
        Servo_SetSpeed_Yaw(PIDupdate(&XPID,  JY61P_Data->z));
        if(XPID.setpoint >= 0){
            Servo_SetSpeed_Yaw(-300);
        }
        else{
            Servo_SetSpeed_Yaw(300);
        }
        if (JY61P_Data->z < 15 &&  JY61P_Data->z > -15) {
            CAR_Mode_3_Flag = 1;
            Servo_SetSpeed_Yaw(0);
            break;
        }
    }
    while (CAR_Mode_3_Flag == 1) {
        x = 191-(XYPacket[0] * 100 + XYPacket[1] * 10 + XYPacket[2] + XYPacket[3] * 0.1);
        if (x <= 190) {
            CAR_Mode_3_Flag = 2;
            Servo_SetSpeed_Yaw(0);
            break;
        }
        Gyro_Struct *JY61P_Data = get_angle();
        if (JY61P_Data->z >= 10) Run_flag = 1;
        else if (JY61P_Data->z <= 10)Run_flag = 0; 
        if (Run_flag == 0)Servo_SetSpeed_Yaw(120);
        else Servo_SetSpeed_Yaw(-120);
    }
    if (VOFA_GetRxFlag()) {
        x = 191-(XYPacket[0] * 100 + XYPacket[1] * 10 + XYPacket[2] + XYPacket[3] * 0.1);
        if (x >= 190) {
            if(x_last > 0){
                Servo_SetSpeed_Yaw(-120);
                last_Flag = 1; 
            }
            else {
                Servo_SetSpeed_Yaw(120);
                last_Flag = 1;
            }
        }
        else {
            x_last = x;
        }
        if (last_Flag == 0) {
            XPID.setpoint = Tran(x)*57.3;
            Gyro_Struct *JY61P_Data = get_angle();
            Angle_Init = JY61P_Data->z;
            if (x < 0) Servo_SetSpeed_Yaw(120); 
            else if(x > 0) Servo_SetSpeed_Yaw(-120);
        }
        else {
            last_Flag = 0;
        }
    }
    Gyro_Struct *JY61P_Data = get_angle();
    float Temp =PIDupdate(&XPID, JY61P_Data->z-Angle_Init);
    Servo_SetSpeed_Yaw(Temp);             
    Delay_ms(20);
    while (JY61P_Data->z-Angle_Init > XPID.setpoint - 3 && JY61P_Data->z-Angle_Init < XPID.setpoint + 3) {
        Servo_SetSpeed_Yaw(0);
        LED_Open();
    }
}

void CAR_Mode_4(void)
{
    if (VOFA_GetRxFlag()) {
        x = 191-(XYPacket[0] * 100 + XYPacket[1] * 10 + XYPacket[2] + XYPacket[3] * 0.1);
        if (x >= 190) {
            if(x_last > 0){
                Servo_SetSpeed_Yaw(-120);
                last_Flag = 1; 
            }
            else {
                Servo_SetSpeed_Yaw(120);
                last_Flag = 1;
            }
        }
        else {
            x_last = x;
        }
        if (last_Flag == 0) {
            XPID.setpoint = Tran(x)*57.3;
            Gyro_Struct *JY61P_Data = get_angle();
            Angle_Init = JY61P_Data->z;
            if (x < 0) Servo_SetSpeed_Yaw(120); 
            else if(x > 0) Servo_SetSpeed_Yaw(-120);
        }
        else {
            last_Flag = 0;
        }
    }
    Gyro_Struct *JY61P_Data = get_angle();
    float Temp =PIDupdate(&XPID, JY61P_Data->z-Angle_Init);
    Servo_SetSpeed_Yaw(Temp);             
    Delay_ms(20);
    // if (Flag) 
    // {
    //     Gyro_Struct *JY61P_Data = get_angle();
    //     float Angle_Increment = 0;
    //     Angle_Init =  JY61P_Data->z;
    //     while (Angle_Increment > 91 || Angle_Increment < 89) {
    //         Gyro_Struct *JY61P_Data = get_angle();
    //         Angle_Increment = JY61P_Data->z -  Angle_Init;
    //     }
    //     Angle_Init =  JY61P_Data->z;
    //     count = 0;
    //     Runstate += 1;
    //     if (Runstate == 4)Runstate = 0;
    // }
    // count+=0.7;
    // switch (Runstate) 
    // {
    //     case 0:
    //         XPID.setpoint = atan2((50-count),50) * 57.296;
    //         break;
    //     case 1:
    //         XPID.setpoint = atan2(-50,(50+count)) * 57.296;
    //         break;
    //     case 2:
    //         XPID.setpoint = atan2((-50+count),150) * 57.296;
    //         break;
    //     case 3:
    //         XPID.setpoint = atan2(50,(150-count)) * 57.296;
    //         break;
    // }
    // Gyro_Struct *JY61P_Data = get_angle();
    // float Angle_Increment = JY61P_Data->z -  Angle_Init;
    // Servo_SetSpeed_Yaw(PIDupdate(&XPID, Angle_Increment));
    // Delay_ms(20);
}