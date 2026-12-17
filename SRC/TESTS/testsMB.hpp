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
  
  unsigned short bridge = 0;
  unsigned short sum = 0;
  unsigned short fors = 0;
  unsigned short state = 0;
  unsigned short pwm_conf = 0;
    
  bool test_work = false;
  
  // Конфигурация PWM: Импульс[мкс] Пауза[мкс] Длительность[мкс]
  constexpr static unsigned short config_pulses[][5] = {
    {10, 10,  333}, 
    {10, 70, 3222},
    {25, 25,  333},
    {25, 75, 3222},
    {25, 50,  500}
  };
  
};