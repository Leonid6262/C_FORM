#pragma once

#include "set_uart.hpp"
#include "menu_navigation.hpp"
#include "PeripheralsInit.hpp"
#include "pulses.hpp"
#include "handlers_IRQ.hpp"
#include "c_pulses.hpp"
#include "mbUartDriver.hpp"
#include "mb_rtu_slave.hpp"
#include "mbDataProxy.hpp"

enum class EUart0Mode : unsigned char {
  Terminal = 0,
  Modbus   = 1
};

class CFactory {
public:     
  static CMBSLAVE* create_MBslave();
  static void Peripherals_init();               
  static CMenuNavigation* createMN(CC_PULSES&);
  static void control_set(CMenuNavigation&); 
  static CC_PULSES createCPulses(); 
  
  static inline EUart0Mode g_uart0_mode = EUart0Mode::Terminal;
  static inline EUart0Mode get_Uart0Mode() { return g_uart0_mode; }
  static inline bool get_Pin1()    { return !(((P::G5->PIN) & (1UL << bg::Pin1)) != 0); }
};

