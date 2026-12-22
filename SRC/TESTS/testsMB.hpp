#pragma once

#include "pulses.hpp"
#include "bool_name.hpp"
#include "mbDataProxy.hpp"

class CTEST_MB {
  public:
  CTEST_MB(CPULSES&, CModbusDataProxy&);  
  CModbusDataProxy& rModbusData;
  void c_pulses();
  
  private:
  CPULSES& r_pulses;  
  
  void update_modbus_data();
  
  unsigned short sum = 0;
  unsigned short fors = 0;
  unsigned short state = 0;
  unsigned short pwm_conf = 0;
    
  bool test_work = false;
  
};