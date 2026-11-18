#include "SIFU.hpp"
#include <stdlib.h>

void CSIFU::rising_puls() {
  
  // Текущий номер импульса (1...6)
  N_Pulse = (N_Pulse % s_const.N_PULSES) + 1;  
  
  // Фронт ИУ рабочего моста
  if (forward_bridge) { StartForwardBridgePWM0(); }
  // Фронт ИУ  форсировочного моста
  else if (back_bridge) { StartBackBridgePWM0(); }
  
  // Задание момента выключения ИУ
  RISING_MR0 = static_cast<signed int>(LPC_TIM3->MR0);
  LPC_TIM3->MR1 = static_cast<unsigned int>(RISING_MR0 + puls_width);
  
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
  P::G3->SET = bg::OFF_PULSES;       
  P::SC->PCONP &= ~CLKPWR_PCONP_PCPWM0; // Выкл. PWM
  
}

void CSIFU::forward_bridge_pulses_On() {
  forward_bridge = true;
  back_bridge = false;
}

void CSIFU::back_bridge_pulses_On() {
  back_bridge = true;
  forward_bridge = false;
}

void CSIFU::all_bridge_pulses_Off() {
  forward_bridge = false;
  back_bridge = false;
}

void CSIFU::set_pwm_puls_width(unsigned short pwm_puls_width){ 
  this->pwm_puls_width = pwm_puls_width;
}
void CSIFU::set_pwm_puls_pause(unsigned short pwm_puls_pause){ 
  this->pwm_puls_pause = pwm_puls_pause;
}
void CSIFU::set_puls_width(unsigned short puls_width_deg){ 
  puls_width = (puls_width_deg * 10000) / 180;
}

CSIFU::CSIFU(){}   

void CSIFU::init_and_start(unsigned short pwm_puls_width, unsigned short pwm_puls_pause, unsigned short puls_width_deg) {
  
  this->pwm_puls_width = pwm_puls_width;
  this->pwm_puls_pause = pwm_puls_pause;
  puls_width = (puls_width_deg * 10000) / 180;
  
  LPC_TIM3->MCR = 0x00000000;        // Compare TIM3 с MR0 и MR1, с прерываниями (disabled)
  LPC_TIM3->IR = 0xFFFFFFFF;         // Очистка флагов прерываний
  LPC_TIM3->TCR |= TIM3_TCR_START;   // Старт таймера TIM3
  
  LPC_TIM3->TC = 0;
  LPC_TIM3->MR0 = s_const._60gr;
  LPC_TIM3->MR1 = s_const._60gr + puls_width;
  LPC_TIM3->CCR = TIM3_CAPTURE_RI;    // Захват T3 по фронту CAP1 без прерываний
  LPC_TIM3->MCR = TIM3_COMPARE_MR0;   // Compare TIM3 с MR0 - enabled
  LPC_TIM3->MCR |= TIM3_COMPARE_MR1;  // Compare TIM3 с MR1 - enabled
  
  NVIC_EnableIRQ(TIMER3_IRQn);
 
}
