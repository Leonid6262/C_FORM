#pragma once
#include "LPC407x_8x_177x_8x.h"
#include "lpc177x_8x_clkpwr.h"
#include "ControlBits.hpp"
#include "lpc177x_8x_mcpwm.h"

namespace P { 
  constexpr LPC_GPIO_TypeDef* G0 = LPC_GPIO0;
  constexpr LPC_GPIO_TypeDef* G1 = LPC_GPIO1;
  constexpr LPC_GPIO_TypeDef* G2 = LPC_GPIO2;
  constexpr LPC_GPIO_TypeDef* G3 = LPC_GPIO3;
  constexpr LPC_GPIO_TypeDef* G4 = LPC_GPIO4;
  constexpr LPC_GPIO_TypeDef* G5 = LPC_GPIO5;
  
  constexpr LPC_TIM_TypeDef* SYST = LPC_TIM0;
  constexpr LPC_TIM_TypeDef* TIM1 = LPC_TIM1;
  constexpr LPC_TIM_TypeDef* TIM2 = LPC_TIM2;
  constexpr LPC_TIM_TypeDef* TIM3 = LPC_TIM3;
  
  constexpr LPC_UART_TypeDef* UART0 = LPC_UART0;
  constexpr LPC_UART_TypeDef* UART2 = LPC_UART2;
  
  constexpr LPC_SSP_TypeDef* SPI1 = LPC_SSP1;
  
  constexpr LPC_GPDMA_TypeDef*  GPDMA = LPC_GPDMA;
    
  constexpr LPC_IOCON_TypeDef* IOCON = LPC_IOCON; 
  
  constexpr LPC_SC_TypeDef* SC = LPC_SC;           
  
  constexpr LPC_EMC_TypeDef* EMC = LPC_EMC;        

  constexpr LPC_PWM_TypeDef* PWM_DAC = LPC_PWM1;  
  
  constexpr LPC_RTC_TypeDef* RTC = LPC_RTC;
  
  constexpr LPC_EEPROM_TypeDef* EEPROM = LPC_EEPROM;
  
  constexpr LPC_PWM_TypeDef* PULS_PWM = LPC_PWM0;  // PWM ИУ

}

class CPERIPHERIALS_INIT {

public:
  
  void initDOutputs() {      
    // Дискретные выходы
    P::G3->CLR = 0xFFFFFFFF;
    P::G3->SET = 0x3F3F0000;   // V6...V1, U6...U1
    P::G3->DIR = 0x3F3F0000;  
    
    P::G1->CLR = 0xFFFFFFFF;
  }
    
  void powerON() {
    P::SC->PCONP |= CLKPWR_PCONP_PCTIM0;
    P::SC->PCONP |= CLKPWR_PCONP_PCTIM1;
    P::SC->PCONP |= CLKPWR_PCONP_PCTIM2;
    P::SC->PCONP |= CLKPWR_PCONP_PCTIM3;    
      
    P::SC->PCONP |= CLKPWR_PCONP_PCUART0;      
  }
  
  void initIOCON() {    
    P::IOCON->P0_2 = bf::IOCON_U0_TXD;          // U0_TXD
    P::IOCON->P0_3 = bf::IOCON_U0_RXD;          // U0_RXD    
  }
  
  void initTimers() {     
    P::SYST->PR =  6 - 1;  // 10 МГц, 1 тик = 0.1 мкс
    P::TIM1->PR = 60 - 1;  // 1 МГц, 1 тик = 1.0 мкс
    P::TIM2->PR = 60 - 1;  // 1 МГц
    P::TIM3->PR = 60 - 1;  // 1 МГц   
    P::SYST->TCR |= 0x1;   // Включение системного таймера (TIM0)
  }
  
  void initMCpwm() {
    MCPWM_Init(LPC_MCPWM);
    LPC_MCPWM->CON_CLR = 0xffffffff;
    
    MCPWM_CHANNEL_CFG_Type ch_setup;
    
    ch_setup.channelType = MCPWM_CHANNEL_EDGE_MODE;
    ch_setup.channelDeadtimeEnable = DISABLE;
    ch_setup.channelDeadtimeValue = 0;
    ch_setup.channelUpdateEnable = ENABLE;
    ch_setup.channelTimercounterValue = 0;
    ch_setup.channelPulsewidthValue = 0;
    ch_setup.channelPeriodValue = 0;  
    ch_setup.channelClkValue  = 60;  
    ch_setup.channelPolarity = MCPWM_CHANNEL_PASSIVE_LO;
    
    MCPWM_ConfigChannel(LPC_MCPWM, MCPWM_CHANNEL_1, &ch_setup);
    MCPWM_ConfigChannel(LPC_MCPWM, MCPWM_CHANNEL_2, &ch_setup);
  }
  
};

// Системный таймер
class SysT { public: inline static unsigned int TC() { return P::SYST->TC; } };
