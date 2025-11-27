#include "ti/devices/msp/m0p/mspm0g350x.h"
#include "math.h"
#include "Other.h"

float clamp(float value, float min, float max) 
{
    if (value < min) 
	{
        return min;
    } 
	else if (value > max) 
	{
        return max;
    } 
	else 
	{
        return value;
    }
}

/**
  * 函    数：次方函数
  * 返 回 值：返回值等于X的Y次方
  */
uint32_t Pow(uint32_t X, uint32_t Y)
{
	uint32_t Result = 1;	//设置结果初值为1
	while (Y --)			//执行Y次
	{
		Result *= X;		//将X累乘到结果
	}
	return Result;
}

float Tran(int16_t len)
{
	float angle = 0;
	angle = atanf((float)len / Distance);
	return angle;
}
