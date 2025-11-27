#include "ti/devices/msp/m0p/mspm0g350x.h"
#include "ti_msp_dl_config.h"
#include "ti/system/Other.h"
#include "ti/System/Delay.h"


void LED_Open(void)
{
    DL_GPIO_setPins(LED_PORT, LED_Pin_PIN);
}

void LED_Close(void)
{
    DL_GPIO_clearPins(LED_PORT, LED_Pin_PIN);
}