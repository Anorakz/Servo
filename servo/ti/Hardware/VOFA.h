#ifndef __VOFA_H
#define __VOFA_H

extern uint8_t XYPacket[8];
extern uint8_t XY_Flag;
extern uint8_t PitchPacket[4];
extern uint8_t Flag;

void VOFA_Init(void);
void VOFA_SendByte(uint8_t Byte);
void VOFA_SendArray(uint8_t *Array, uint16_t Length);
void VOFA_SendString(char *String);
void VOFA_SendNumber(uint32_t Number, uint8_t Length);
void VOFA_Printf(char *format, ...);
uint8_t VOFA_GetRxFlag(void); 

#endif