#pragma once

#include "LPC407x_8x_177x_8x.h"
#include "bool_name.hpp"
#include "PeripheralsInit.hpp"
#include "mbDataProxy.hpp"

class CPULSES {
 public:
  CPULSES(CModbusDataProxy&);
  CModbusDataProxy& rModbusData;
  
  void FU_bridge_pulses_On(bool, signed int);   // Подать импульсы на мост вперёд
  void FV_bridge_pulses_On(signed int);         // Подать импульсы на мост вперёд
  void BU_bridge_pulses_On(signed int);         // Подать импульсы на мост назад
  void BV_bridge_pulses_On(signed int);         // Подать импульсы на мост назад
  void all_bridge_pulses_Off();                 // Снять импульсы с обоих мостов   

  void init_and_start(unsigned short, unsigned short, unsigned short);  // Инициализация
  void rising_puls();     // Фронт импульса
  void faling_puls();     // Спад импульса 
  
  void set_pwm_puls_width(unsigned short);
  void set_pwm_puls_pause(unsigned short);
  void set_puls_width(unsigned short);
  void set_n_config(unsigned short);
  
  signed int T;
  // Структура констант
  struct SIFUConst {    
    static constexpr signed short _60gr = (60 * 10000 + 90) / 180;
    static constexpr signed short _18gr = (18 * 10000 + 90) / 180;
    static constexpr signed short t_fors = 25; // [us]
    static constexpr unsigned int N_PULSES = 6;
  } s_const;
  
   unsigned char N_Pulse = 1;

private:
  
  unsigned short pwm_puls_width;
  unsigned short pwm_puls_pause;
  unsigned short puls_width;
  unsigned short n_config;
  
  void update_modbus_data();
  
  static constexpr unsigned int pulsesAll_U[] = { 
    0x00, 
    0x21 << bg::FIRST_PULS_PORT_U, 
    0x03 << bg::FIRST_PULS_PORT_U, 
    0x06 << bg::FIRST_PULS_PORT_U, 
    0x0C << bg::FIRST_PULS_PORT_U, 
    0x18 << bg::FIRST_PULS_PORT_U,
    0x30 << bg::FIRST_PULS_PORT_U 
  }; 
  static constexpr unsigned int pulsesAll_U1k[] = { 
    0x00, 
    0x09 << bg::FIRST_PULS_PORT_U, 
    0x09 << bg::FIRST_PULS_PORT_U, 
    0x09 << bg::FIRST_PULS_PORT_U, 
    0x09 << bg::FIRST_PULS_PORT_U, 
    0x09 << bg::FIRST_PULS_PORT_U,
    0x09 << bg::FIRST_PULS_PORT_U 
  }; 
  static constexpr unsigned int pulsesAll_V[] = { 
    0x00, 
    0x21 << bg::FIRST_PULS_PORT_V, 
    0x03 << bg::FIRST_PULS_PORT_V, 
    0x06 << bg::FIRST_PULS_PORT_V, 
    0x0C << bg::FIRST_PULS_PORT_V, 
    0x18 << bg::FIRST_PULS_PORT_V,
    0x30 << bg::FIRST_PULS_PORT_V 
  }; 
  
  static constexpr unsigned short ClkValue = 60; /* (ClkValue = PeripheralClock / 1000000) */
  
  inline void StartForwardBridgeMC1pwm() { //SUM3, Channel_1, P1:25
    LPC_MCPWM->LIM1 = (pwm_puls_width + pwm_puls_pause) * ClkValue; 
    LPC_MCPWM->MAT1 = pwm_puls_pause * ClkValue;
    
    MCPWM_Stop(LPC_MCPWM, DISABLE, ENABLE , DISABLE);   
    
    LPC_MCPWM->TC1 = (pwm_puls_width * ClkValue) - ClkValue;   
    
    MCPWM_Start(LPC_MCPWM, DISABLE, ENABLE, DISABLE  );   
    
    LPC_IOCON->P1_25 = 4;     
  }
  
  inline void StartForwardBridgeMC2pwm() { //SUM4, Channel_2, P1:28
    LPC_MCPWM->LIM2 = (pwm_puls_width + pwm_puls_pause) * ClkValue; /* (ClkValue = PeripheralClock / 1000000) */
    LPC_MCPWM->MAT2 = pwm_puls_pause * ClkValue;
    
    MCPWM_Stop(LPC_MCPWM, DISABLE, DISABLE , ENABLE);
    
    LPC_MCPWM->TC2 = (pwm_puls_width * ClkValue) - ClkValue;
    
    MCPWM_Start(LPC_MCPWM, DISABLE, DISABLE, ENABLE  );
    
    LPC_IOCON->P1_28 = 4;
    
  }
  
  
  inline void StartForwardBridgePWM0() { //SUM0, PWM0:2, P1:3
    
    if(n_config == 5){
      P::G3->CLR = pulsesAll_U1k[((N_Pulse - 1) % s_const.N_PULSES) + 1];
    }else{
      P::G3->CLR = pulsesAll_U[((N_Pulse - 1) % s_const.N_PULSES) + 1];
    }
    
    P::SC->PCONP |= CLKPWR_PCONP_PCPWM0;
    
    P::PULS_PWM->PR  = PWM_div_0 - 1;
    P::PULS_PWM->MCR = MR0R; // Reset TC on MR0
    P::PULS_PWM->MR0 = pwm_puls_width + pwm_puls_pause;
    P::PULS_PWM->MR2 = pwm_puls_width;
    P::PULS_PWM->LER = LER_023;
    P::PULS_PWM->PCR |= PCR_PWMENA2;   
    // Важно
    P::PULS_PWM->TCR = COUNTER_RESET; // Обнулили TC и PR
    P::PULS_PWM->TC  = LPC_PWM0->MR0; // Вручную ставим счетчик в значение финиша    
    // Настройка вывода
    P::IOCON->P1_3 = IOCON_P_PWM; // P1_3 -> PWM   
    P::PULS_PWM->TCR = COUNTER_START; // Запуск

  } 

  inline void StartBackBridgePWM0() { //SUM1, PWM0:3, P1:5
    
    P::G3->CLR =  pulsesAll_U[((N_Pulse - 1) % s_const.N_PULSES) + 1];
    
    P::SC->PCONP |= CLKPWR_PCONP_PCPWM0; 
    
    P::PULS_PWM->PR = PWM_div_0 - 1;
    P::PULS_PWM->MCR = MR0R; // Reset TC on MR0
    P::PULS_PWM->MR0 = pwm_puls_width + pwm_puls_pause;
    P::PULS_PWM->MR3 = pwm_puls_width;
    P::PULS_PWM->LER = LER_023; 
    P::PULS_PWM->PCR |= PCR_PWMENA3;
    // Важно
    P::PULS_PWM->TCR = COUNTER_RESET; // Обнулили TC и PR
    P::PULS_PWM->TC  = LPC_PWM0->MR0; // Вручную ставим счетчик в значение финиша
    // Настройка вывода
    P::IOCON->P1_5 = IOCON_P_PWM; // P1_5 -> PWM
    P::PULS_PWM->TCR = COUNTER_START; // Запускаем
  }
    
  bool forward_bridge_F1 = false;
  bool WITH_FORS = false;
  bool back_bridge_B1 = false;
  bool forward_bridge_F2 = false;
  bool back_bridge_B2 = false;
  signed int RISING_MR0;
  
  PulsPhase puls_phase = PulsPhase::RISING;

  // -- Аппаратные константы ----------------------------------------------------------------------

  static constexpr unsigned int PWM_div_0 = 60;       // Делитель частоты

  static constexpr unsigned int IOCON_P_PWM = 0x03;   // Тип портов - PWM
  static constexpr unsigned int IOCON_P_PORT = 0x00;  // Тип портов - Port

  static constexpr unsigned int PCR_PWMENA2 = 0x400;
  static constexpr unsigned int PCR_PWMENA3 = 0x800;
  static constexpr unsigned int LER_023 = 0x0B;
  static constexpr unsigned int MR0R = 1 << 1;
  static constexpr unsigned int COUNTER_CLR = 0x00;
  static constexpr unsigned int COUNTER_RESET = 0x02;
  static constexpr unsigned int COUNTER_STOP = 0x0B;
  static constexpr unsigned int COUNTER_START = 0x09;

  static constexpr unsigned int TIM3_TCR_START = 0x01;

  static constexpr unsigned int TIM3_COMPARE_MR0 = 0x01;
  static constexpr unsigned int TIM3_COMPARE_MR1 = 0x08;
  static constexpr unsigned int TIM3_CAPTURE_RI = 0x08;
};
