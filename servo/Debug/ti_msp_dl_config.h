/*
 * Copyright (c) 2023, Texas Instruments Incorporated - http://www.ti.com
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/*
 *  ============ ti_msp_dl_config.h =============
 *  Configured MSPM0 DriverLib module declarations
 *
 *  DO NOT EDIT - This file is generated for the MSPM0G350X
 *  by the SysConfig tool.
 */
#ifndef ti_msp_dl_config_h
#define ti_msp_dl_config_h

#define CONFIG_MSPM0G350X
#define CONFIG_MSPM0G3507

#if defined(__ti_version__) || defined(__TI_COMPILER_VERSION__)
#define SYSCONFIG_WEAK __attribute__((weak))
#elif defined(__IAR_SYSTEMS_ICC__)
#define SYSCONFIG_WEAK __weak
#elif defined(__GNUC__)
#define SYSCONFIG_WEAK __attribute__((weak))
#endif

#include <ti/devices/msp/msp.h>
#include <ti/driverlib/driverlib.h>
#include <ti/driverlib/m0p/dl_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 *  ======== SYSCFG_DL_init ========
 *  Perform all required MSP DL initialization
 *
 *  This function should be called once at a point before any use of
 *  MSP DL.
 */


/* clang-format off */

#define POWER_STARTUP_DELAY                                                (16)


#define GPIO_HFXT_PORT                                                     GPIOA
#define GPIO_HFXIN_PIN                                             DL_GPIO_PIN_5
#define GPIO_HFXIN_IOMUX                                         (IOMUX_PINCM10)
#define GPIO_HFXOUT_PIN                                            DL_GPIO_PIN_6
#define GPIO_HFXOUT_IOMUX                                        (IOMUX_PINCM11)
#define CPUCLK_FREQ                                                     80000000



/* Defines for Servo_Yaw */
#define Servo_Yaw_INST                                                    TIMG12
#define Servo_Yaw_INST_IRQHandler                              TIMG12_IRQHandler
#define Servo_Yaw_INST_INT_IRQN                                (TIMG12_INT_IRQn)
#define Servo_Yaw_INST_CLK_FREQ                                         10000000
/* GPIO defines for channel 1 */
#define GPIO_Servo_Yaw_C1_PORT                                             GPIOB
#define GPIO_Servo_Yaw_C1_PIN                                     DL_GPIO_PIN_24
#define GPIO_Servo_Yaw_C1_IOMUX                                  (IOMUX_PINCM52)
#define GPIO_Servo_Yaw_C1_IOMUX_FUNC                IOMUX_PINCM52_PF_TIMG12_CCP1
#define GPIO_Servo_Yaw_C1_IDX                                DL_TIMER_CC_1_INDEX

/* Defines for Servo_Roll */
#define Servo_Roll_INST                                                    TIMG8
#define Servo_Roll_INST_IRQHandler                              TIMG8_IRQHandler
#define Servo_Roll_INST_INT_IRQN                                (TIMG8_INT_IRQn)
#define Servo_Roll_INST_CLK_FREQ                                         1000000
/* GPIO defines for channel 0 */
#define GPIO_Servo_Roll_C0_PORT                                            GPIOA
#define GPIO_Servo_Roll_C0_PIN                                     DL_GPIO_PIN_7
#define GPIO_Servo_Roll_C0_IOMUX                                 (IOMUX_PINCM14)
#define GPIO_Servo_Roll_C0_IOMUX_FUNC                IOMUX_PINCM14_PF_TIMG8_CCP0
#define GPIO_Servo_Roll_C0_IDX                               DL_TIMER_CC_0_INDEX




/* Defines for OLED */
#define OLED_INST                                                           I2C1
#define OLED_INST_IRQHandler                                     I2C1_IRQHandler
#define OLED_INST_INT_IRQN                                         I2C1_INT_IRQn
#define OLED_BUS_SPEED_HZ                                                 500000
#define GPIO_OLED_SDA_PORT                                                 GPIOA
#define GPIO_OLED_SDA_PIN                                         DL_GPIO_PIN_16
#define GPIO_OLED_IOMUX_SDA                                      (IOMUX_PINCM38)
#define GPIO_OLED_IOMUX_SDA_FUNC                       IOMUX_PINCM38_PF_I2C1_SDA
#define GPIO_OLED_SCL_PORT                                                 GPIOA
#define GPIO_OLED_SCL_PIN                                         DL_GPIO_PIN_17
#define GPIO_OLED_IOMUX_SCL                                      (IOMUX_PINCM39)
#define GPIO_OLED_IOMUX_SCL_FUNC                       IOMUX_PINCM39_PF_I2C1_SCL


/* Defines for VOFA */
#define VOFA_INST                                                          UART0
#define VOFA_INST_FREQUENCY                                             10000000
#define VOFA_INST_IRQHandler                                    UART0_IRQHandler
#define VOFA_INST_INT_IRQN                                        UART0_INT_IRQn
#define GPIO_VOFA_RX_PORT                                                  GPIOA
#define GPIO_VOFA_TX_PORT                                                  GPIOA
#define GPIO_VOFA_RX_PIN                                          DL_GPIO_PIN_31
#define GPIO_VOFA_TX_PIN                                          DL_GPIO_PIN_28
#define GPIO_VOFA_IOMUX_RX                                        (IOMUX_PINCM6)
#define GPIO_VOFA_IOMUX_TX                                        (IOMUX_PINCM3)
#define GPIO_VOFA_IOMUX_RX_FUNC                         IOMUX_PINCM6_PF_UART0_RX
#define GPIO_VOFA_IOMUX_TX_FUNC                         IOMUX_PINCM3_PF_UART0_TX
#define VOFA_BAUD_RATE                                                  (115200)
#define VOFA_IBRD_10_MHZ_115200_BAUD                                         (5)
#define VOFA_FBRD_10_MHZ_115200_BAUD                                        (27)
/* Defines for Master */
#define Master_INST                                                        UART1
#define Master_INST_FREQUENCY                                           10000000
#define Master_INST_IRQHandler                                  UART1_IRQHandler
#define Master_INST_INT_IRQN                                      UART1_INT_IRQn
#define GPIO_Master_RX_PORT                                                GPIOB
#define GPIO_Master_TX_PORT                                                GPIOB
#define GPIO_Master_RX_PIN                                         DL_GPIO_PIN_5
#define GPIO_Master_TX_PIN                                         DL_GPIO_PIN_4
#define GPIO_Master_IOMUX_RX                                     (IOMUX_PINCM18)
#define GPIO_Master_IOMUX_TX                                     (IOMUX_PINCM17)
#define GPIO_Master_IOMUX_RX_FUNC                      IOMUX_PINCM18_PF_UART1_RX
#define GPIO_Master_IOMUX_TX_FUNC                      IOMUX_PINCM17_PF_UART1_TX
#define Master_BAUD_RATE                                                (115200)
#define Master_IBRD_10_MHZ_115200_BAUD                                       (5)
#define Master_FBRD_10_MHZ_115200_BAUD                                      (27)





/* Port definition for Pin Group LED */
#define LED_PORT                                                         (GPIOB)

/* Defines for Pin: GPIOB.6 with pinCMx 23 on package pin 58 */
#define LED_Pin_PIN                                              (DL_GPIO_PIN_6)
#define LED_Pin_IOMUX                                            (IOMUX_PINCM23)
/* Defines for Key1: GPIOB.8 with pinCMx 25 on package pin 60 */
#define Button_Key1_PORT                                                 (GPIOB)
#define Button_Key1_PIN                                          (DL_GPIO_PIN_8)
#define Button_Key1_IOMUX                                        (IOMUX_PINCM25)
/* Defines for Key2: GPIOB.23 with pinCMx 51 on package pin 22 */
#define Button_Key2_PORT                                                 (GPIOB)
#define Button_Key2_PIN                                         (DL_GPIO_PIN_23)
#define Button_Key2_IOMUX                                        (IOMUX_PINCM51)
/* Defines for Key3: GPIOB.26 with pinCMx 57 on package pin 28 */
#define Button_Key3_PORT                                                 (GPIOB)
#define Button_Key3_PIN                                         (DL_GPIO_PIN_26)
#define Button_Key3_IOMUX                                        (IOMUX_PINCM57)
/* Defines for Key4: GPIOB.27 with pinCMx 58 on package pin 29 */
#define Button_Key4_PORT                                                 (GPIOB)
#define Button_Key4_PIN                                         (DL_GPIO_PIN_27)
#define Button_Key4_IOMUX                                        (IOMUX_PINCM58)
/* Defines for Key5: GPIOA.29 with pinCMx 4 on package pin 36 */
#define Button_Key5_PORT                                                 (GPIOA)
#define Button_Key5_PIN                                         (DL_GPIO_PIN_29)
#define Button_Key5_IOMUX                                         (IOMUX_PINCM4)
/* Port definition for Pin Group IIC_Software */
#define IIC_Software_PORT                                                (GPIOA)

/* Defines for SCL: GPIOA.1 with pinCMx 2 on package pin 34 */
#define IIC_Software_SCL_PIN                                     (DL_GPIO_PIN_1)
#define IIC_Software_SCL_IOMUX                                    (IOMUX_PINCM2)
/* Defines for SDA: GPIOA.0 with pinCMx 1 on package pin 33 */
#define IIC_Software_SDA_PIN                                     (DL_GPIO_PIN_0)
#define IIC_Software_SDA_IOMUX                                    (IOMUX_PINCM1)
/* Port definition for Pin Group Servo_Yaw_GPIO */
#define Servo_Yaw_GPIO_PORT                                              (GPIOA)

/* Defines for PIN_0: GPIOA.24 with pinCMx 54 on package pin 25 */
#define Servo_Yaw_GPIO_PIN_0_PIN                                (DL_GPIO_PIN_24)
#define Servo_Yaw_GPIO_PIN_0_IOMUX                               (IOMUX_PINCM54)
/* Defines for PIN_1: GPIOA.26 with pinCMx 59 on package pin 30 */
#define Servo_Yaw_GPIO_PIN_1_PIN                                (DL_GPIO_PIN_26)
#define Servo_Yaw_GPIO_PIN_1_IOMUX                               (IOMUX_PINCM59)

/* clang-format on */

void SYSCFG_DL_init(void);
void SYSCFG_DL_initPower(void);
void SYSCFG_DL_GPIO_init(void);
void SYSCFG_DL_SYSCTL_init(void);
void SYSCFG_DL_SYSCTL_CLK_init(void);
void SYSCFG_DL_Servo_Yaw_init(void);
void SYSCFG_DL_Servo_Roll_init(void);
void SYSCFG_DL_OLED_init(void);
void SYSCFG_DL_VOFA_init(void);
void SYSCFG_DL_Master_init(void);


bool SYSCFG_DL_saveConfiguration(void);
bool SYSCFG_DL_restoreConfiguration(void);

#ifdef __cplusplus
}
#endif

#endif /* ti_msp_dl_config_h */
