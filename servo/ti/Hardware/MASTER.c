#include "ti/devices/msp/m0p/mspm0g350x.h"   // 包含 MSP432 微控制器相关的头文件
#include "ti_msp_dl_config.h"               // 包含系统配置相关的头文件
#include <stdarg.h>                         // 包含变参处理相关的头文件
#include <stdio.h>                          // 包含标准输入输出相关的头文件
#include "ti/System/Other.h"

// 定义全局变量
uint8_t Master_RxFlag;                     // 串口接收标志位，用于表示是否接收到数据
uint8_t Master_state;                      // 当前状态，用于切换不同处理逻辑

// 初始化 Open mv 模块
void Master_Init(void)
{
    // 清除串口中断标志
    NVIC_ClearPendingIRQ(Master_INST_INT_IRQN);
    // 使能串口中断
    NVIC_EnableIRQ(Master_INST_INT_IRQN);
}

//串口发送单个字符
void Master_SendByte(uint8_t Byte) 
{
    //while (DL_UART_isTXFIFOFull(UART0)); // 等待发送缓冲区为空
    while( DL_UART_isBusy(Master_INST) == true );
    DL_UART_Main_transmitData(Master_INST, Byte); // 发送字节
}

// 串口发送数组
void Master_SendArray(uint8_t *Array, uint16_t Length) 
{
    for (uint16_t i = 0; i < Length; i++) 
	{
        Master_SendByte(Array[i]);
    }
}

// 串口发送字符串
void Master_SendString(char *String) 
{
    while (*String !=0 && String !=0) 
	{
        Master_SendByte(*String++);
    }
}

/**
  * 函    数：串口发送数字
  * 参    数：Number 要发送的数字，范围：0~4294967295
  * 参    数：Length 要发送数字的长度，范围：0~10
  * 返 回 值：无
  */
void Master_SendNumber(uint32_t Number, uint8_t Length)
{
	uint8_t i;
	for (i = 0; i < Length; i ++)		//根据数字长度遍历数字的每一位
	{
		Master_SendByte(Number / Pow(10, Length - i - 1) % 10 + '0');	//依次调用Master_SendByte发送每位数字
	}
}

/**
  * 函    数：自己封装的prinf函数
  * 参    数：format 格式化字符串
  * 参    数：... 可变的参数列表
  * 返 回 值：无
  */
void Master_Printf(char *format, ...)
{
	char String[100];				//定义字符数组
	va_list arg;					//定义可变参数列表数据类型的变量arg
	va_start(arg, format);			//从format开始，接收参数列表到arg变量
	vsprintf(String, format, arg);	//使用vsprintf打印格式化字符串和参数列表到字符数组中
	va_end(arg);					//结束变量arg
	Master_SendString(String);		//串口发送字符数组（字符串）
}

// 获取接收标志位
uint8_t Master_GetRxFlag(void) 
{
    // 如果接收到数据，返回 1 并清除标志位
    if (Master_RxFlag == 1) 
	{
        Master_RxFlag = 0;                 // 清除标志位，防止重复触发
        return 1;                           // 表示已接收数据
    }
    return 0;                               // 没有接收到数据
}

void Master_INST_IRQHandler(void) 
{     
    static uint8_t RxState = 0;        // 定义表示当前状态机状态的静态变量
    static uint8_t pRxPacket = 0;    // 定义表示当前接收数据位置的静态变量
    // 检查串口中断是否由接收触发
    if (DL_UART_getPendingInterrupt(Master_INST) == DL_UART_IIDX_RX) 
	{
        uint8_t RxData = DL_UART_Main_receiveData(Master_INST);            // 读取数据寄存器，存放在接收的数据变量

        // switch (RxState)
        // {
        //     case 0: // 接收包头
		// 		pRxPacket = 0; // 重置索引
		// 		switch(RxData)
		// 		{
		// 			case '@'://接收速度包头
		// 				RxState = 1;
		// 				break;															

		// 			case '&'://接收停止位
		// 				RxState = 2;	//接收完成	
		// 			    break;
		// 		}
        //         break;
	
		// 	case 1:	//接收角度数据
		// 		if(pRxPacket > 16)
		// 		{
		// 			RxState = 2;
		// 			pRxPacket = 0;
		// 			break;
		// 		}
        //         if (SpeedPacket > 0) SpeedPacket[pRxPacket] = RxData - 48;    // 存储接收到的数据
        //         else SpeedPacket[pRxPacket] = 0;
		// 		pRxPacket++;
        //         break;				

		// 	case 2:
		// 		Master_RxFlag = 1;	  //接收完成一个数据包
		// 		RxState = 0;
		// 		break;     
        // }
        // 清除串口中断状态
        DL_UART_clearInterruptStatus(Master_INST, DL_UART_INTERRUPT_RX);
        // 设置接收标志位为 1，表示已接收数据
    }
}