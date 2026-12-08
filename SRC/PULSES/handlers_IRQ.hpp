#pragma once

#include "pulses.hpp"

/* Синглтон-прокси для доступа к TIMER_IRQHandler() */

class CProxyHandlerTIMER {
  
public:  
  CPULSES* pPuls;
  void set_pointers(CPULSES*);
  static CProxyHandlerTIMER& getInstance(); 
  
  static constexpr unsigned int IRQ_MR0 = 0x01;
  static constexpr unsigned int IRQ_MR1 = 0x02;
  
private:
    CProxyHandlerTIMER() = default; 
    CProxyHandlerTIMER(const CProxyHandlerTIMER&) = delete;
    CProxyHandlerTIMER& operator=(const CProxyHandlerTIMER&) = delete;    
};


