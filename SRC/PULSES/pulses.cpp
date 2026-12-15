#include "pulses.hpp"
#include "pause_us.hpp"
#include <stdlib.h>

void CPULSES::rising_puls() {
  
  switch (puls_phase) {
  case PulsPhase::RISING:
    puls_phase = PulsPhase::U_FORS; 
    // Текущий номер импульса (1...6)
    N_Pulse = (N_Pulse % s_const.N_PULSES) + 1;
    
    if      (forward_bridge_F1)           { StartForwardBridgePWM0();   } // импульсы U, шим SUM0
    else if (back_bridge_B1)              { StartBackBridgePWM0();      } // импульсы U, шим SUM1
    else if (forward_bridge_F2)           { StartForwardBridgeMC1pwm(); } // импульсы V, шим SUM3
    else if (back_bridge_B2)              { StartForwardBridgeMC2pwm(); } // импульсы V, шим SUM4   
    
    if(WITH_FORS && (n_config == 4)){
      P::IOCON->P1_5 = IOCON_P_PORT;  // P1_3 -> Port
      P::G1->CLR = 1UL << bg::SUM1;   // Fors On
    }    
    // Задание момента выключения ИУ
    RISING_MR0 = static_cast<signed int>(LPC_TIM3->MR0);
    LPC_TIM3->MR1 = static_cast<unsigned int>(RISING_MR0 + puls_width);     
    // Следующий заход через t_fors
    LPC_TIM3->MR0 = static_cast<unsigned int>(RISING_MR0 + s_const.t_fors); 
    
    return;
  case PulsPhase::U_FORS:
  default: 
    if(WITH_FORS && (n_config == 4)){
      P::IOCON->P1_5 = IOCON_P_PORT;  // P1_3 -> Port
      P::G1->SET = 1UL << bg::SUM1;   // Fors Off
    }   
    puls_phase = PulsPhase::RISING;
    LPC_TIM3->MR0 = static_cast<unsigned int>(RISING_MR0 + T);      // Установка следующего значения MR0 
  }
}

// Выключения портов и PWM при окончании ИУ
void CPULSES::faling_puls() {
  
  P::IOCON->P1_3 = IOCON_P_PORT;  // P1_3 -> Port
  P::G1->CLR = 1UL << bg::SUM0; 
  
  P::IOCON->P1_5 = IOCON_P_PORT;  // P1_5 -> Port 
  if(!WITH_FORS){ P::G1->CLR = 1UL << bg::SUM1; }
   
  P::G3->SET = bg::OFF_PULSES_U; 
  P::G3->SET = bg::OFF_PULSES_V; 
  
  P::SC->PCONP &= ~CLKPWR_PCONP_PCPWM0; // Выкл. PWM
  
  MCPWM_Stop(LPC_MCPWM, DISABLE, ENABLE, ENABLE);  
  LPC_IOCON->P1_25 = IOCON_P_PORT;
  P::G1->CLR = 1UL << bg::SUM3; 
  LPC_IOCON->P1_28 = IOCON_P_PORT;
  P::G1->CLR = 1UL << bg::SUM4; 
  
  update_modbus_data();  
  
}

void CPULSES::FU_bridge_pulses_On(bool WITH_FORS, signed int T) {
  this->T = T;
  this->WITH_FORS = WITH_FORS;
  forward_bridge_F1 = true;
  back_bridge_B1 = false;
  forward_bridge_F2 = false;
  back_bridge_B2 = false;
}

void CPULSES::FV_bridge_pulses_On(signed int T) { 
  this->T = T;
  WITH_FORS = false;
  forward_bridge_F2 = true;
  back_bridge_B2 = false;
  forward_bridge_F1 = false;
  back_bridge_B1 = false;
}

void CPULSES::BU_bridge_pulses_On(signed int T) {
  this->T = T;
  WITH_FORS = false;
  back_bridge_B1 = true;
  forward_bridge_F1 = false;
  back_bridge_B2 = false;
  forward_bridge_F2 = false;
}

void CPULSES::BV_bridge_pulses_On(signed int T) {
  this->T = T;
  WITH_FORS = false;
  back_bridge_B2 = true;
  forward_bridge_F2 = false;
  back_bridge_B1 = false;
  forward_bridge_F1 = false;
}

void CPULSES::all_bridge_pulses_Off() {
  WITH_FORS = false;
  forward_bridge_F1 = false;
  back_bridge_B1 = false;
  forward_bridge_F2 = false;
  back_bridge_B2 = false;
}

void CPULSES::set_pwm_puls_width(unsigned short pwm_puls_width){ 
  this->pwm_puls_width = pwm_puls_width;
}
void CPULSES::set_pwm_puls_pause(unsigned short pwm_puls_pause){ 
  this->pwm_puls_pause = pwm_puls_pause;
}
void CPULSES::set_puls_width(unsigned short puls_width_deg){ 
  puls_width = (puls_width_deg * 10000 + 90) / 180;
}

void CPULSES::set_n_config(unsigned short n_config){
  this->n_config = n_config;
}

CPULSES::CPULSES( CModbusDataProxy& rModbusData) : rModbusData(rModbusData){}   

void CPULSES::init_and_start(unsigned short pwm_puls_width, unsigned short pwm_puls_pause, unsigned short puls_width_deg) {
  
  this->pwm_puls_width = pwm_puls_width;
  this->pwm_puls_pause = pwm_puls_pause;
  puls_width = (puls_width_deg * 10000 + 90) / 180;
  
  LPC_TIM3->MCR = 0x00000000;        // Compare TIM3 с MR0 и MR1, с прерываниями (disabled)
  LPC_TIM3->IR = 0xFFFFFFFF;         // Очистка флагов прерываний
  LPC_TIM3->TCR |= TIM3_TCR_START;   // Старт таймера TIM3
  
  LPC_TIM3->TC = 0;
  T = s_const._60gr;
  LPC_TIM3->MR0 = T;
  LPC_TIM3->MR1 = T + puls_width;
  LPC_TIM3->MCR = TIM3_COMPARE_MR0;   // Compare TIM3 с MR0 - enabled
  LPC_TIM3->MCR |= TIM3_COMPARE_MR1;  // Compare TIM3 с MR1 - enabled
  
  NVIC_EnableIRQ(TIMER3_IRQn);
}

void CPULSES::update_modbus_data() { 
  //--- Обновление данных для MoBus (F03, F04), запись по F06 ---
  /*if(rModbusData.getInstance().isDirty) {
    rModbusData.getInstance().isDirty = false;
    rSet.getSettings().RAlarm1 = rModbusData.getInstance().registers[CModbusDataProxy::RegAlarm1].value;
    rSet.getSettings().RAlarm2 = rModbusData.getInstance().registers[CModbusDataProxy::RegAlarm2].value;
  } 
  if(rModbusData.getInstance().registers[CModbusDataProxy::RegSaveEEP].value == CModbusDataProxy::SaveCode) {
    rModbusData.getInstance().registers[CModbusDataProxy::RegSaveEEP].value = 0;
    rSet.saveSettings();
  } */
  rModbusData.getInstance().registers[CModbusDataProxy::RegStatus].value = 123;
  rModbusData.getInstance().registers[CModbusDataProxy::RegR].value      = 456;
  //rModbusData.getInstance().registers[CModbusDataProxy::RegAlarm1].value = rSet.getSettings().RAlarm1;
  //rModbusData.getInstance().registers[CModbusDataProxy::RegAlarm2].value = rSet.getSettings().RAlarm2; 
}
