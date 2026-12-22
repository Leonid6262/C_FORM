#pragma once

#include "LPC407x_8x_177x_8x.h"
#include "bool_name.hpp"
#include "PeripheralsInit.hpp"

class CPULSES {
 public:
  CPULSES();

  void init_and_start(unsigned short);  // Инициализация
  void rising_puls();     // Фронт импульса
  void faling_puls();     // Спад импульса 

  signed int T;
  
  // Структура констант
  struct SIFUConst {    
    static constexpr signed short _3_33ms = 3333;       //(60 * 10000 + 90) / 180; [us]
    static constexpr signed short _1ms = 1000;          //(18 * 10000 + 90) / 180; [us]
    static constexpr signed short t_fors = 50;          // [us]
    static constexpr unsigned int N_PULSES = 6;         // 
  } s_const;
  
  unsigned char N_Pulse = 1;
    
  enum class PulsPhase  { RISING = 0, U_FORS = 1 };
  enum class N_SUM      { SUM0, SUM1, _2SUM };
  enum class M_FORS     { NO_FORS, WITH_FORS };
  enum class N_PWM_CONF { _10_10_333, _10_70_3222, _25_25_333, _25_75_3222, _25_50_500_2, _25_75_0_3 };
  enum class P_STATE    { STOP, WORK };
  
  struct {  
    N_SUM SUM = N_SUM::SUM0;            // SUM0, SUM1
    M_FORS FORS = M_FORS::NO_FORS;
    N_PWM_CONF PWM_CONF = N_PWM_CONF::_10_10_333;
    P_STATE STATE = P_STATE::STOP;  
  }BRIDGE;
  
  struct {    
    unsigned short pwm_puls_width;
    unsigned short pwm_puls_pause;
    unsigned short puls_width;    
  }PWM_CONF;
  
    // Конфигурация PWM: Импульс[мкс] Пауза[мкс] Длительность[мкс]
  constexpr static unsigned short config_pulses[][6] = {
    {10, 10,  333}, 
    {10, 70, 3222},
    {25, 25,  333},
    {25, 75, 3222},
    {25, 50,  500},
    {25, 75,    0},
  };
  
private:
  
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
    LPC_MCPWM->LIM1 = (PWM_CONF.pwm_puls_width + PWM_CONF.pwm_puls_pause) * ClkValue; 
    LPC_MCPWM->MAT1 = PWM_CONF.pwm_puls_pause * ClkValue;
    
    MCPWM_Stop(LPC_MCPWM, DISABLE, ENABLE , DISABLE);   
    
    LPC_MCPWM->TC1 = (PWM_CONF.pwm_puls_width * ClkValue) - ClkValue;   
    
    MCPWM_Start(LPC_MCPWM, DISABLE, ENABLE, DISABLE  );   
    
    LPC_IOCON->P1_25 = 4;     
  }
  
  inline void StartForwardBridgeMC2pwm() { //SUM4, Channel_2, P1:28
    LPC_MCPWM->LIM2 = (PWM_CONF.pwm_puls_width + PWM_CONF.pwm_puls_pause) * ClkValue; /* (ClkValue = PeripheralClock / 1000000) */
    LPC_MCPWM->MAT2 = PWM_CONF.pwm_puls_pause * ClkValue;
    
    MCPWM_Stop(LPC_MCPWM, DISABLE, DISABLE , ENABLE);
    
    LPC_MCPWM->TC2 = (PWM_CONF.pwm_puls_width * ClkValue) - ClkValue;
    
    MCPWM_Start(LPC_MCPWM, DISABLE, DISABLE, ENABLE  );
    
    LPC_IOCON->P1_28 = 4;
    
  }
  
  inline void StartForwardBridgePWM0_2SUM() { //SUM0,SUM1
    P::G3->CLR = pulsesAll_U[((N_Pulse - 1) % s_const.N_PULSES) + 1];
    
    P::SC->PCONP |= CLKPWR_PCONP_PCPWM0;
    
    P::PULS_PWM->PR  = PWM_div_0 - 1;
    P::PULS_PWM->MCR = MR0R; // Reset TC on MR0
    P::PULS_PWM->MR0 = PWM_CONF.pwm_puls_width + PWM_CONF.pwm_puls_pause;
    P::PULS_PWM->MR2 = PWM_CONF.pwm_puls_width;
    P::PULS_PWM->MR3 = PWM_CONF.pwm_puls_width;
    P::PULS_PWM->LER = LER_023;
    
    P::PULS_PWM->PCR |= PCR_PWMENA2;
    P::PULS_PWM->PCR |= PCR_PWMENA3;
    
    // Важно
    P::PULS_PWM->TCR = COUNTER_RESET; // Обнулили TC и PR
    P::PULS_PWM->TC  = LPC_PWM0->MR0; // Вручную ставим счетчик в значение финиша    
    // Настройка вывода
    P::IOCON->P1_3 = IOCON_P_PWM; // P1_3 -> PWM   
    P::IOCON->P1_5 = IOCON_P_PWM; // P1_5 -> PWM
    P::PULS_PWM->TCR = COUNTER_START; // Запуск
  }
  
  inline void StartForwardBridgePWM0() { //SUM0, PWM0:2, P1:3
    
    if(BRIDGE.PWM_CONF == N_PWM_CONF::_25_50_500_2){
      P::G3->CLR = pulsesAll_U1k[((N_Pulse - 1) % s_const.N_PULSES) + 1];
      T = s_const._1ms;
    }else{
      P::G3->CLR = pulsesAll_U[((N_Pulse - 1) % s_const.N_PULSES) + 1];
      T = s_const._3_33ms;
    }
    
    P::SC->PCONP |= CLKPWR_PCONP_PCPWM0;
    
    P::PULS_PWM->PR  = PWM_div_0 - 1;
    P::PULS_PWM->MCR = MR0R; // Reset TC on MR0
    P::PULS_PWM->MR0 = PWM_CONF.pwm_puls_width + PWM_CONF.pwm_puls_pause;
    P::PULS_PWM->MR2 = PWM_CONF.pwm_puls_width;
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
    P::PULS_PWM->MR0 = PWM_CONF.pwm_puls_width + PWM_CONF.pwm_puls_pause;
    P::PULS_PWM->MR3 = PWM_CONF.pwm_puls_width;
    P::PULS_PWM->LER = LER_023; 
    P::PULS_PWM->PCR |= PCR_PWMENA3;
    // Важно
    P::PULS_PWM->TCR = COUNTER_RESET; // Обнулили TC и PR
    P::PULS_PWM->TC  = LPC_PWM0->MR0; // Вручную ставим счетчик в значение финиша
    // Настройка вывода
    P::IOCON->P1_5 = IOCON_P_PWM; // P1_5 -> PWM
    P::PULS_PWM->TCR = COUNTER_START; // Запускаем
  }
  
  signed int RISING_MR0;
  bool start_no_off = false;
  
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
