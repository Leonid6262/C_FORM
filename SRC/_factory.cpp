#include "factory.hpp"

#pragma location = ".dma_buffers" 
__root unsigned char CMBSLAVE::tx_mbs_buffer[CMBSLAVE::TRANSACTION_LENGTH];

#pragma location = ".dma_buffers"
__root unsigned char CMBSLAVE::rx_mbs_buffer[CMBSLAVE::TRANSACTION_LENGTH];

using EUART = CSET_UART::EUartInstance;

void CFactory::Peripherals_init() {  
  CPERIPHERIALS_INIT cpi; 
  cpi.initDOutputs();
  cpi.powerON();
  cpi.initIOCON();
  cpi.initTimers();
  cpi.initMCpwm();
}

// ModBus slave
unsigned short AddressSlave = 1;
CMBSLAVE CFactory::create_MBslave() {  
  static CDMAcontroller cont_dma;                                                               // Управление каналами DMA
  auto& udrv = CMBUartDriver::getInstance();      
  udrv.init(CSET_UART::configure(EUART::UART_0), UART0_IRQn, &cont_dma);                        // Конфигурация и инициализация UART-0    
  static CMBSLAVE instance(udrv, CModbusDataProxy::getInstance(), &AddressSlave);
  return instance; 
}
extern "C" void UART0_IRQHandler(void) { CMBUartDriver::getInstance().irq_handler(); }          // Вызов обработчика UART-0

CTEST_MB CFactory::createTMB(){                                                                 // Контроль ИУ по MB 
  static CPULSES pulses;   
  CProxyHandlerTIMER::getInstance().set_pointers(&pulses);
  static CTEST_MB instance(pulses, CModbusDataProxy::getInstance());
  return instance; 
}

