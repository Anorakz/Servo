#include "ti/devices/msp/m0p/mspm0g350x.h"
#include "ti_msp_dl_config.h"

void Delay_us(uint32_t us) 
{ 
  delay_cycles( (CPUCLK_FREQ / 1000 / 1000)*us); 
}

void Delay_ms(uint32_t ms) 
{ 
  delay_cycles( (CPUCLK_FREQ / 1000)*ms); 
}

void Delay_s(uint32_t s) 
{ 
  delay_cycles( (CPUCLK_FREQ)*s); 
}