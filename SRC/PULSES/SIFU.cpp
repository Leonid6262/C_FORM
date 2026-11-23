#include "SIFU.hpp"
#include "pause_us.hpp"
#include <stdlib.h>

void CSIFU::rising_puls() {
  
  if(WITH_FORS){ 
    
    switch (puls_phase) {
    case PulsPhase::RISING:
      puls_phase = PulsPhase::U_FORS; 
      // Текущий номер импульса (1...6)
      N_Pulse = (N_Pulse % s_const.N_PULSES) + 1;
      if(forward_bridge_F1) { 
        StartForwardBridgePWM0(); 
        Pause_us(2);
        P::IOCON->P1_5 = IOCON_P_PORT;  // P1_3 -> Port
        P::G1->SET = 1UL << bg::SUM1; 
      }
      // Задание момента выключения ИУ
      RISING_MR0 = static_cast<signed int>(LPC_TIM3->MR0);
      LPC_TIM3->MR1 = static_cast<unsigned int>(RISING_MR0 + puls_width);     
      // Следующий заход через t_fors
      LPC_TIM3->MR0 = static_cast<unsigned int>(RISING_MR0 + s_const.t_fors); 
      return;
    case PulsPhase::U_FORS:
    default: 
      P::IOCON->P1_5 = IOCON_P_PORT;  // P1_3 -> Port
      P::G1->CLR = 1UL << bg::SUM1; 
      puls_phase = PulsPhase::RISING;
    }
    
  }else{
    // Текущий номер импульса (1...6)
    N_Pulse = (N_Pulse % s_const.N_PULSES) + 1;      
    // Фронт ИУ
    if      (forward_bridge_F1)           { StartForwardBridgePWM0();   }
    else if (back_bridge_B1)              { StartBackBridgePWM0();      }
    else if (forward_bridge_F2)           { StartForwardBridgeMC1pwm(); }
    else if (back_bridge_B2)              { StartForwardBridgeMC2pwm(); }    
    // Задание момента выключения ИУ
    RISING_MR0 = static_cast<signed int>(LPC_TIM3->MR0);    
    LPC_TIM3->MR1 = static_cast<unsigned int>(RISING_MR0 + puls_width);    
  }
  
  switch (Operating_mode) {   
    // ---СИФУ не синхронизировано, ИУ следуют через 60 градусов--- 
  case EOperating_mode::NO_SYNC:
    LPC_TIM3->MR0 = static_cast<unsigned int>(RISING_MR0 + s_const._60gr);      // Установка следующего значения MR0   
    break;    
  case EOperating_mode::NORMAL:
    break;    
  case EOperating_mode::RESYNC:
    break;    
  case EOperating_mode::PHASING:
    break;   
  }   
  
}

// Выключения портов и PWM при окончании ИУ
void CSIFU::faling_puls() {
  
  P::IOCON->P1_3 = IOCON_P_PORT;  // P1_3 -> Port
  P::G1->CLR = 1UL << bg::SUM0; 
  P::IOCON->P1_5 = IOCON_P_PORT;  // P1_5 -> Port
  P::G1->CLR = 1UL << bg::SUM1;
  
  P::G3->SET = bg::OFF_PULSES_U; 
  P::G3->SET = bg::OFF_PULSES_V; 
  
  P::SC->PCONP &= ~CLKPWR_PCONP_PCPWM0; // Выкл. PWM
  
  MCPWM_Stop(LPC_MCPWM, DISABLE, ENABLE, ENABLE);  
  LPC_IOCON->P1_25 = IOCON_P_PORT;
  P::G1->CLR = 1UL << bg::SUM3; 
  LPC_IOCON->P1_28 = IOCON_P_PORT;
  P::G1->CLR = 1UL << bg::SUM4; 
  
}

void CSIFU::FU_bridge_pulses_On(bool WITH_FORS) {
  this->WITH_FORS = WITH_FORS;
  forward_bridge_F1 = true;
  back_bridge_B1 = false;
  forward_bridge_F2 = false;
  back_bridge_B2 = false;
}

void CSIFU::FV_bridge_pulses_On() {
  WITH_FORS = false;
  forward_bridge_F2 = true;
  back_bridge_B2 = false;
  forward_bridge_F1 = false;
  back_bridge_B1 = false;
}

void CSIFU::BU_bridge_pulses_On() {
  WITH_FORS = false;
  back_bridge_B1 = true;
  forward_bridge_F1 = false;
  back_bridge_B2 = false;
  forward_bridge_F2 = false;
}

void CSIFU::BV_bridge_pulses_On() {
  WITH_FORS = false;
  back_bridge_B2 = true;
  forward_bridge_F2 = false;
  back_bridge_B1 = false;
  forward_bridge_F1 = false;
}

void CSIFU::all_bridge_pulses_Off() {
  WITH_FORS = false;
  forward_bridge_F1 = false;
  back_bridge_B1 = false;
  forward_bridge_F2 = false;
  back_bridge_B2 = false;
}

void CSIFU::set_pwm_puls_width(unsigned short pwm_puls_width){ 
  this->pwm_puls_width = pwm_puls_width;
}
void CSIFU::set_pwm_puls_pause(unsigned short pwm_puls_pause){ 
  this->pwm_puls_pause = pwm_puls_pause;
}
void CSIFU::set_puls_width(unsigned short puls_width_deg){ 
  puls_width = (puls_width_deg * 10000 + 90) / 180;
}

CSIFU::CSIFU(){}   

void CSIFU::init_and_start(unsigned short pwm_puls_width, unsigned short pwm_puls_pause, unsigned short puls_width_deg) {
  
  this->pwm_puls_width = pwm_puls_width;
  this->pwm_puls_pause = pwm_puls_pause;
  puls_width = (puls_width_deg * 10000 + 90) / 180;
  
  LPC_TIM3->MCR = 0x00000000;        // Compare TIM3 с MR0 и MR1, с прерываниями (disabled)
  LPC_TIM3->IR = 0xFFFFFFFF;         // Очистка флагов прерываний
  LPC_TIM3->TCR |= TIM3_TCR_START;   // Старт таймера TIM3
  
  LPC_TIM3->TC = 0;
  LPC_TIM3->MR0 = s_const._60gr;
  LPC_TIM3->MR1 = s_const._60gr + puls_width;
  LPC_TIM3->MCR = TIM3_COMPARE_MR0;   // Compare TIM3 с MR0 - enabled
  LPC_TIM3->MCR |= TIM3_COMPARE_MR1;  // Compare TIM3 с MR1 - enabled
  
  Operating_mode = EOperating_mode::NO_SYNC;
  
  NVIC_EnableIRQ(TIMER3_IRQn);
 
}
