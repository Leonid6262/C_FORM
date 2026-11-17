#include "factory.hpp"

using ESET  = CEEPSettings;
using EUART = CSET_UART::EUartInstance;

void CFactory::Peripherals_init() {  
    CPERIPHERIALS_INIT cpi; 
    cpi.initDOutputs();
    cpi.powerON();
    cpi.initIOCON();
    cpi.initTimers();
}

StatusRet CFactory::load_settings()   { return ESET::getInstance().loadSettings(); }        // Загрузка уставок

CMenuNavigation CFactory::createMN() {                                                      // Пультовый терминал
  auto& udrv = CTerminalUartDriver::getInstance();                                          // Конфигурация и инициализация UART-0 
  udrv.init(CSET_UART::configure(EUART::UART_0, ESET::getInstance()), UART0_IRQn);  
  return CMenuNavigation(udrv, ESET::getInstance());
}
extern "C" void UART0_IRQHandler(void) { CTerminalUartDriver::getInstance().irq_handler(); }  // Вызов обработчика UART-0

void CFactory::start_SIFU(){ 
  static CSIFU sifu;  
  CProxyHandlerTIMER::getInstance().set_pointers(&sifu);
  sifu.init_and_start();
}

// Контроль загрузки. При ошибке КС требуется зпись дефолтных уставок 
void CFactory::control_set(CMenuNavigation& rMN) {  
  if(ESET::getInstance().err_load == StatusRet::ERROR) {
    
    unsigned int prev_TC0 = SysT::TC();
    bool led_on = false; 
    unsigned int dTrsPhase = 0; 
    constexpr bool only_fn_enter = true;
    constexpr unsigned int LED_PAUSED  = 2000000;
    
    while(ESET::getInstance().save_status == State::OFF) {
      // Индикация
      dTrsPhase = SysT::TC() - prev_TC0;
      if(dTrsPhase > LED_PAUSED) {
        prev_TC0 = SysT::TC();
        led_on = !led_on;
      } 
      // Ожидание записи дефолтных уставок (Fn+Enter)
      rMN.get_key(only_fn_enter);
    }     
  }  
}
