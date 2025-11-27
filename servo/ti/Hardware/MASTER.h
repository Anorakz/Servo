#ifndef __MASTER_H
#define __MASTER_H

void Master_Init(void);
void Master_Init(void);
void Master_SendByte(uint8_t Byte);
void Master_SendArray(uint8_t *Array, uint16_t Length);
void Master_SendString(char *String);
void Master_SendNumber(uint32_t Number, uint8_t Length);
void Master_Printf(char *format, ...);
uint8_t Master_GetRxFlag(void);  

#endif