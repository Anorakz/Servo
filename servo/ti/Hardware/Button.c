#include "ti/devices/msp/m0p/mspm0g350x.h"
#include "ti_msp_dl_config.h"
#include "ti/system/Other.h"
#include "ti/System/Delay.h"
#include "VOFA.h"

uint8_t ButtonNum = 0;		//定义变量，默认键码值为0

void Button_Init(void)
{
	DL_GPIO_initDigitalInputFeatures(
    Button_Key1_IOMUX,                    // PINCM 寄存器索引（对应具体引脚）
    DL_GPIO_INVERSION_DISABLE,     // 不反转输入
    DL_GPIO_RESISTOR_PULL_UP,      // 启用上拉电阻
    DL_GPIO_HYSTERESIS_DISABLE,    // 是否启用迟滞（可选）
    DL_GPIO_WAKEUP_DISABLE         // 是否启用唤醒（可选）
	);
		DL_GPIO_initDigitalInputFeatures(
    Button_Key2_IOMUX,                    // PINCM 寄存器索引（对应具体引脚）
    DL_GPIO_INVERSION_DISABLE,     // 不反转输入
    DL_GPIO_RESISTOR_PULL_UP,      // 启用上拉电阻
    DL_GPIO_HYSTERESIS_DISABLE,    // 是否启用迟滞（可选）
    DL_GPIO_WAKEUP_DISABLE         // 是否启用唤醒（可选）
	);
		DL_GPIO_initDigitalInputFeatures(
    Button_Key3_IOMUX,                    // PINCM 寄存器索引（对应具体引脚）
    DL_GPIO_INVERSION_DISABLE,     // 不反转输入
    DL_GPIO_RESISTOR_PULL_UP,      // 启用上拉电阻
    DL_GPIO_HYSTERESIS_DISABLE,    // 是否启用迟滞（可选）
    DL_GPIO_WAKEUP_DISABLE         // 是否启用唤醒（可选）
	);
			DL_GPIO_initDigitalInputFeatures(
    Button_Key4_IOMUX,                    // PINCM 寄存器索引（对应具体引脚）
    DL_GPIO_INVERSION_DISABLE,     // 不反转输入
    DL_GPIO_RESISTOR_PULL_UP,      // 启用上拉电阻
    DL_GPIO_HYSTERESIS_DISABLE,    // 是否启用迟滞（可选）
    DL_GPIO_WAKEUP_DISABLE         // 是否启用唤醒（可选）
	);
			DL_GPIO_initDigitalInputFeatures(
    Button_Key5_IOMUX,                    // PINCM 寄存器索引（对应具体引脚）
    DL_GPIO_INVERSION_DISABLE,     // 不反转输入
    DL_GPIO_RESISTOR_PULL_UP,      // 启用上拉电阻
    DL_GPIO_HYSTERESIS_DISABLE,    // 是否启用迟滞（可选）
    DL_GPIO_WAKEUP_DISABLE         // 是否启用唤醒（可选）
	);
}


void Button_GetNum(void)
{
	if (DL_GPIO_readPins(GPIOB, Button_Key1_PIN) == 0)			//读PB1输入寄存器的状态，如果为0，则代表按键1按下
	{
		Delay_ms(20);											//延时消抖
		while (DL_GPIO_readPins(GPIOA, Button_Key1_PIN) == 0);	//等待按键松手
		Delay_ms(20);											//延时消抖
		ButtonNum = 1;												//置键码为1
	}
	if (DL_GPIO_readPins(GPIOB, Button_Key2_PIN) == 0)			//读PB1输入寄存器的状态，如果为0，则代表按键1按下
	{
		Delay_ms(20);											//延时消抖
		while (DL_GPIO_readPins(GPIOB, Button_Key2_PIN) == 0);	//等待按键松手
		Delay_ms(20);											//延时消抖
		ButtonNum = 2;												//置键码为1
	}
	if (DL_GPIO_readPins(GPIOB, Button_Key3_PIN) == 0)			//读PB1输入寄存器的状态，如果为0，则代表按键1按下
	{
		Delay_ms(20);											//延时消抖
		while (DL_GPIO_readPins(GPIOB, Button_Key3_PIN) == 0);	//等待按键松手
		Delay_ms(20);											//延时消抖
		ButtonNum = 3;												//置键码为1
	}
	if (DL_GPIO_readPins(GPIOB, Button_Key4_PIN) == 0)			//读PB1输入寄存器的状态，如果为0，则代表按键1按下
	{
		Delay_ms(20);											//延时消抖
		while (DL_GPIO_readPins(GPIOA, Button_Key4_PIN) == 0);	//等待按键松手
		Delay_ms(20);											//延时消抖
		ButtonNum = 4;												//置键码为1
	}
	if (DL_GPIO_readPins(GPIOA, Button_Key5_PIN) == 0)			//读PB1输入寄存器的状态，如果为0，则代表按键1按下
	{
		Delay_ms(20);											//延时消抖
		while (DL_GPIO_readPins(GPIOA, Button_Key5_PIN) == 0);	//等待按键松手
		Delay_ms(20);											//延时消抖
		ButtonNum = 5;												//置键码为1
	}
}