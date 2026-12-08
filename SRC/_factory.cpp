#include "factory.hpp"

using EUART = CSET_UART::EUartInstance;

void CFactory::Peripherals_init() {  
    CPERIPHERIALS_INIT cpi; 
    cpi.initDOutputs();
    cpi.powerON();
    cpi.initIOCON();
    cpi.initTimers();
    cpi.initMCpwm();
}

CMenuNavigation CFactory::createMN(CC_PULSES& cpulses) {        // Пультовый терминал
  auto& udrv = CTerminalUartDriver::getInstance();              // Конфигурация и инициализация UART-0 
  udrv.init(CSET_UART::configure(EUART::UART_0), UART0_IRQn);  
  return CMenuNavigation(udrv, cpulses);
}

extern "C" void UART0_IRQHandler(void) { CTerminalUartDriver::getInstance().irq_handler(); }  // Вызов обработчика UART-0

CC_PULSES CFactory::createCPulses(){                            // Контроль ИУ
  static CPULSES pulses;   
  CProxyHandlerTIMER::getInstance().set_pointers(&pulses);
  return CC_PULSES(pulses);
}
