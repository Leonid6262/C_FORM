#pragma once

#include "crc16.hpp"
#include "settings_eep.hpp"
#include "set_uart.hpp"
#include "menu_navigation.hpp"
#include "PeripheralsInit.hpp"

#include "SIFU.hpp"
#include "handlers_IRQ.hpp"

class CFactory {
public:     
  static void Peripherals_init(); 
  static StatusRet load_settings();                 
  static CMenuNavigation createMN();
  static void control_set(CMenuNavigation&); 
  static void start_SIFU(); 
};

