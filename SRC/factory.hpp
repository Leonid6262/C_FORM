#pragma once

#include "set_uart.hpp"
#include "menu_navigation.hpp"
#include "PeripheralsInit.hpp"
#include "pulses.hpp"
#include "handlers_IRQ.hpp"
#include "c_pulses.hpp"

class CFactory {
public:     
  static void Peripherals_init();               
  static CMenuNavigation createMN(CC_PULSES&);
  static void control_set(CMenuNavigation&); 
  static CC_PULSES createCPulses(); 
};

