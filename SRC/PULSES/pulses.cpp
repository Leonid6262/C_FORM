#include "pulses.hpp"
#include "pause_us.hpp"
#include <stdlib.h>

void CPULSES::rising_puls() {
  
  switch (puls_phase) {
  case PulsPhase::RISING:
    puls_phase = PulsPhase::U_FORS; 
    // Текущий номер импульса (1...6)
    N_Pulse = (N_Pulse % s_const.N_PULSES) + 1;
    
    if(BRIDGE.STATE == P_STATE::WORK){
      if      ((BRIDGE.UV == N_BRIDGE::U) && (BRIDGE.SUM == N_SUM::SUM0))  { StartForwardBridgePWM0();      } // импульсы U, шим SUM0
      else if ((BRIDGE.UV == N_BRIDGE::U) && (BRIDGE.SUM == N_SUM::SUM1))  { StartBackBridgePWM0();         } // импульсы U, шим SUM1
      else if ((BRIDGE.UV == N_BRIDGE::V) && (BRIDGE.SUM == N_SUM::SUM3))  { StartForwardBridgeMC1pwm();    } // импульсы V, шим SUM3
      else if ((BRIDGE.UV == N_BRIDGE::V) && (BRIDGE.SUM == N_SUM::SUM4))  { StartForwardBridgeMC2pwm();    } // импульсы V, шим SUM4
      else if ((BRIDGE.UV == N_BRIDGE::U) && (BRIDGE.SUM == N_SUM::_2SUM)) { StartForwardBridgePWM0_2SUM(); } // импульсы U, шим SUM0 и SUM1                                                                                      
      else if ((BRIDGE.UV == N_BRIDGE::U) && (BRIDGE.SUM == N_SUM::SUM_NO_OFF) && !start_no_off) 
      { 
        start_no_off = true;
        StartForwardBridgePWM0();
        P::G3->SET =  0x3F << bg::FIRST_PULS_PORT_U;
        P::G3->CLR =  0x0B << bg::FIRST_PULS_PORT_U;
      }   
    }
    if((BRIDGE.STATE == P_STATE::STOP) && start_no_off) { P::G3->SET =  0x3F << bg::FIRST_PULS_PORT_U; start_no_off = false; } 
    
    if((BRIDGE.FORS == M_FORS::WITH_FORS) && (BRIDGE.STATE == P_STATE::WORK)){
      P::IOCON->P1_5 = IOCON_P_PORT;  // P1_3 -> Port
      P::G1->CLR = 1UL << bg::SUM1;   // Fors On
    }    
    
    // Задание момента выключения ИУ
    RISING_MR0 = static_cast<signed int>(LPC_TIM3->MR0);
    LPC_TIM3->MR1 = static_cast<unsigned int>(RISING_MR0 + PWM_CONF.puls_width);     
    // Следующий заход через t_fors
    LPC_TIM3->MR0 = static_cast<unsigned int>(RISING_MR0 + s_const.t_fors); 
    
    return;
  case PulsPhase::U_FORS:
  default: 
    if(BRIDGE.FORS == M_FORS::WITH_FORS){
      P::IOCON->P1_5 = IOCON_P_PORT;  // P1_3 -> Port
      P::G1->SET = 1UL << bg::SUM1;   // Fors Off
    }   
    puls_phase = PulsPhase::RISING;
    LPC_TIM3->MR0 = static_cast<unsigned int>(RISING_MR0 + T);      // Установка следующего значения MR0 
  }
}

// Выключения портов и PWM при окончании ИУ
void CPULSES::faling_puls() {
  
  if(start_no_off) return;
  
  P::IOCON->P1_3 = IOCON_P_PORT;  // P1_3 -> Port
  P::G1->CLR = 1UL << bg::SUM0; 
  
  P::IOCON->P1_5 = IOCON_P_PORT;  // P1_5 -> Port 
  if(BRIDGE.FORS == M_FORS::NO_FORS){ P::G1->CLR = 1UL << bg::SUM1; }
   
  P::G3->SET = bg::OFF_PULSES_U; 
  P::G3->SET = bg::OFF_PULSES_V; 
  
  P::SC->PCONP &= ~CLKPWR_PCONP_PCPWM0; // Выкл. PWM
  
  MCPWM_Stop(LPC_MCPWM, DISABLE, ENABLE, ENABLE);  
  LPC_IOCON->P1_25 = IOCON_P_PORT;
  P::G1->CLR = 1UL << bg::SUM3; 
  LPC_IOCON->P1_28 = IOCON_P_PORT;
  P::G1->CLR = 1UL << bg::SUM4; 
}


CPULSES::CPULSES(){}   

void CPULSES::init_and_start(unsigned short puls_width) {

  LPC_TIM3->MCR = 0x00000000;        // Compare TIM3 с MR0 и MR1, с прерываниями (disabled)
  LPC_TIM3->IR = 0xFFFFFFFF;         // Очистка флагов прерываний
  LPC_TIM3->TCR |= TIM3_TCR_START;   // Старт таймера TIM3
  
  LPC_TIM3->TC = 0;

  PWM_CONF.puls_width = puls_width;
  T = s_const._3_33ms;
  LPC_TIM3->MR0 = T;
  LPC_TIM3->MR1 = T + puls_width;
  LPC_TIM3->MCR = TIM3_COMPARE_MR0;   // Compare TIM3 с MR0 - enabled
  LPC_TIM3->MCR |= TIM3_COMPARE_MR1;  // Compare TIM3 с MR1 - enabled
  
  NVIC_EnableIRQ(TIMER3_IRQn);
}


