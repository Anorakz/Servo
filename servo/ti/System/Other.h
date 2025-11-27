#ifndef __OTHER_H
#define __OTHER_H
#include "stdint.h"

#define Distance 200
#define Inv_Distance 0.01
#define X_max 50
#define Yaw_Middle 135
#define Yaw_Start 90
#define Yaw_End 180
#define Y_max 100
#define Roll_Start 95
#define Roll_End 95
#define Y_Start 13.26

float clamp(float value, float min, float max);
uint32_t Pow(uint32_t X, uint32_t Y);
float Tran(int16_t len);

#endif
