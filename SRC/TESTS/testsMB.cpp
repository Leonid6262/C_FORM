#include "testsMB.hpp"

CTEST_MB::CTEST_MB(CPULSES& r_pulses, CModbusDataProxy& rModbusData) : r_pulses(r_pulses), rModbusData(rModbusData){  
  r_pulses.init_and_start(333);
}

void CTEST_MB::c_pulses(){ update_modbus_data(); }

void CTEST_MB::update_modbus_data() { 
  
  bridge = rModbusData.registers[rModbusData.Bridge].value; 
  sum = rModbusData.registers[rModbusData.Sum].value; 
  fors = rModbusData.registers[rModbusData.Fors].value; 
  pwm_conf = rModbusData.registers[rModbusData.PWM_conf].value;
  state = rModbusData.registers[rModbusData.State].value;
  
  r_pulses.BRIDGE.UV          = static_cast<CPULSES::N_BRIDGE>(bridge);
  r_pulses.BRIDGE.SUM         = static_cast<CPULSES::N_SUM>(sum);
  r_pulses.BRIDGE.FORS        = static_cast<CPULSES::M_FORS>(fors);
  r_pulses.BRIDGE.PWM_CONF    = static_cast<CPULSES::N_PWM_CONF>(pwm_conf);
  
  if((state == static_cast<unsigned short>(State::ON)) && !test_work){
    test_work = true;
    
    r_pulses.PWM_CONF.pwm_puls_width = config_pulses[static_cast<unsigned short>(r_pulses.BRIDGE.PWM_CONF)][0];
    r_pulses.PWM_CONF.pwm_puls_pause = config_pulses[static_cast<unsigned short>(r_pulses.BRIDGE.PWM_CONF)][1];
    r_pulses.PWM_CONF.puls_width     = config_pulses[static_cast<unsigned short>(r_pulses.BRIDGE.PWM_CONF)][2];
    
    r_pulses.BRIDGE.STATE = CPULSES::P_STATE::WORK;      
    
  }else if((state == static_cast<unsigned short>(State::OFF)) && test_work){
    test_work = false;
    r_pulses.BRIDGE.STATE = CPULSES::P_STATE::STOP;
  }
  
}
