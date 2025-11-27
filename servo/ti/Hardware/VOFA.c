#include "ti/devices/msp/m0p/mspm0g350x.h"
#include "ti_msp_dl_config.h"
#include <stdarg.h>
#include <stdio.h>
#include "ti/System/Other.h"

uint8_t VOFA_RxFlag;					//定义串口接收的标志位变量
uint8_t VOFA_TxPacket[4];				//定义发送数据包数组，数据包格式：FF 01 02 03 04 FE
uint8_t VOFA_RxPacket[60];			//定义接收数据包数组
uint8_t XYPacket[8] = {1,9,1,0,2,0,0};
uint8_t PitchPacket[4] = {0};
uint8_t XY_Flag = 0;
uint8_t Flag = 0;

void VOFA_Init(void)
{
    //清除串口中断标志
    NVIC_ClearPendingIRQ(VOFA_INST_INT_IRQN);
    //使能串口中断
    NVIC_EnableIRQ(VOFA_INST_INT_IRQN);
}

//串口发送单个字符
void VOFA_SendByte(uint8_t Byte) 
{
    //while (DL_UART_isTXFIFOFull(UART0)); // 等待发送缓冲区为空
    while( DL_UART_isBusy(VOFA_INST) == true );
    DL_UART_Main_transmitData(VOFA_INST, Byte); // 发送字节
}

// 串口发送数组
void VOFA_SendArray(uint8_t *Array, uint16_t Length) 
{
    for (uint16_t i = 0; i < Length; i++) 
	{
        VOFA_SendByte(Array[i]);
    }
}

// 串口发送字符串
void VOFA_SendString(char *String) 
{
    while (*String !=0 && String !=0) 
	{
        VOFA_SendByte(*String++);
    }
}

// 串口发送数据包
void VOFA_SendPacket(void) 
{
    VOFA_SendByte(0xFF);
    VOFA_SendArray(VOFA_TxPacket, 4);
    VOFA_SendByte(0xFE);
}

// 获取接收标志位
uint8_t VOFA_GetRxFlag(void) 
{
    if (VOFA_RxFlag == 1) 
	{
        VOFA_RxFlag = 0;
        return 1;
    }
    return 0;
}

/**
  * 函    数：串口发送数字
  * 参    数：Number 要发送的数字，范围：0~4294967295
  * 参    数：Length 要发送数字的长度，范围：0~10
  * 返 回 值：无
  */
void VOFA_SendNumber(uint32_t Number, uint8_t Length)
{
	uint8_t i;
	for (i = 0; i < Length; i ++)		//根据数字长度遍历数字的每一位
	{
		VOFA_SendByte(Number / Pow(10, Length - i - 1) % 10 + '0');	//依次调用VOFA_SendByte发送每位数字
	}
}

/**
  * 函    数：自己封装的prinf函数
  * 参    数：format 格式化字符串
  * 参    数：... 可变的参数列表
  * 返 回 值：无
  */
void VOFA_Printf(char *format, ...)
{
	char String[100];				//定义字符数组
	va_list arg;					//定义可变参数列表数据类型的变量arg
	va_start(arg, format);			//从format开始，接收参数列表到arg变量
	vsprintf(String, format, arg);	//使用vsprintf打印格式化字符串和参数列表到字符数组中
	va_end(arg);					//结束变量arg
	VOFA_SendString(String);		//串口发送字符数组（字符串）
}

void VOFA_INST_IRQHandler(void) 
{
    static uint8_t RxState = 0;        // 定义表示当前状态机状态的静态变量
    static uint8_t pRxPacket = 0;    // 定义表示当前接收数据位置的静态变量
    // 检查串口中断是否由接收触发
    if (DL_UART_getPendingInterrupt(VOFA_INST) == DL_UART_IIDX_RX) 
	{
        uint8_t RxData = DL_UART_Main_receiveData(VOFA_INST);            // 读取数据寄存器，存放在接收的数据变量

        switch (RxState)
        {
            case 0: // 接收包头
				pRxPacket = 0; // 重置索引
				switch(RxData)
				{
					case '@'://接收速度包头
						RxState = 1;
						break;															
					case '$':
                        RxState = 2;
                        break;
                    case '%':
                        RxState = 0;
                        Flag = 1;
                        break;
                    default:break;
				}
                break;
	
			case 1:	//接收角度数据
                if (RxData == '@') {
                    RxState = 0;
					pRxPacket = 0;
                    VOFA_RxFlag = 1;
					break;
                }
                XYPacket[pRxPacket] = RxData - 48;    // 存储接收到的数据
				pRxPacket++;
                break;	

            case 2:
                if(RxData == '$'){
                    RxState = 0;
                    pRxPacket = 0;
                }
                PitchPacket[pRxPacket] = RxData - 48;
                pRxPacket++;
                break;
            
            default:break;		
        }   
        DL_UART_clearInterruptStatus(VOFA_INST, DL_UART_INTERRUPT_RX);
    }
}

