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
CMBSLAVE* CFactory::create_MBslave() {  
  if(!CFactory::get_Pin1()){
    static CDMAcontroller cont_dma;                                                           // Управление каналами DMA
    auto& udrv = CMBUartDriver::getInstance();      
    g_uart0_mode = EUart0Mode::Modbus;
    udrv.init(CSET_UART::configure(EUART::UART_0), UART0_IRQn, &cont_dma); // Конфигурация и инициализация UART-0    
    static CMBSLAVE instance(udrv, CModbusDataProxy::getInstance(), &AddressSlave);
    return &instance; 
  }
  return nullptr;
}

CMenuNavigation* CFactory::createMN(CC_PULSES& cpulses) {          // Пультовый терминал
  if(CFactory::get_Pin1()){
    auto& udrv = CTerminalUartDriver::getInstance();    
    g_uart0_mode = EUart0Mode::Terminal;
    udrv.init(CSET_UART::configure(EUART::UART_0), UART0_IRQn);  // Конфигурация и инициализация UART-0        
    static CMenuNavigation instance(udrv, cpulses);
    return &instance;
  }
  return nullptr;
}

extern "C" void UART0_IRQHandler(void) { 
  if(CFactory::get_Uart0Mode() == EUart0Mode::Modbus) {
    CMBUartDriver::getInstance().irq_handler();
  }else{
    CTerminalUartDriver::getInstance().irq_handler(); 
  } 
}  // Вызов обработчика UART-0

CC_PULSES CFactory::createCPulses(){                            // Контроль ИУ
  static CPULSES pulses(CModbusDataProxy::getInstance());   
  CProxyHandlerTIMER::getInstance().set_pointers(&pulses);
  return CC_PULSES(pulses);
}
