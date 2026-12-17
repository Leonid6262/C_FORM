#pragma once

#include "set_uart.hpp"
#include "PeripheralsInit.hpp"
#include "pulses.hpp"
#include "handlers_IRQ.hpp"
#include "testsMB.hpp"
#include "mbUartDriver.hpp"
#include "mb_rtu_slave.hpp"
#include "mbDataProxy.hpp"

class CFactory {
public:     
  static void Peripherals_init();   
  static CMBSLAVE create_MBslave();           
  static CTEST_MB createTMB();   
};

