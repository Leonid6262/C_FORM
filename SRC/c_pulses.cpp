#include "c_pulses.hpp"

CC_PULSES::CC_PULSES(CPULSES& r_pulses) : r_pulses(r_pulses){  
  r_pulses.init_and_start
    (p_config1[EConfigP::pwm_width], 
     p_config1[EConfigP::pwm_pause], 
     p_config1[EConfigP::puls_width]); 
}

void CC_PULSES::start(unsigned short bridge){
  test_work = true;
  n_cur_bridge = bridge;
  switch (bridge){
  case EN_Bridge::F_U:
    if(cur_test_config == 5){
      r_pulses.FU_bridge_pulses_On(!with_fors, r_pulses.s_const._18gr); // 300Hz
    }else{     
      r_pulses.FU_bridge_pulses_On(!with_fors, r_pulses.s_const._60gr); // 1000Hz 
    }      
    break; 
  case EN_Bridge::F_UF:
    if(cur_test_config == 5) { test_config5 = false; break; }
    r_pulses.FU_bridge_pulses_On(with_fors, r_pulses.s_const._60gr);  // 300Hz    
    break; 
  case EN_Bridge::B_U:
    if(cur_test_config == 5) { test_config5 = false; break; }
    r_pulses.BU_bridge_pulses_On(r_pulses.s_const._60gr);  // 300Hz
    break;
  case EN_Bridge::F_V:
    if(cur_test_config == 5) { test_config5 = false; break; }
    r_pulses.FV_bridge_pulses_On(r_pulses.s_const._60gr);  // 300Hz
    break;
  case EN_Bridge::B_V:
    if(cur_test_config == 5) { test_config5 = false; break; }
    r_pulses.BV_bridge_pulses_On(r_pulses.s_const._60gr);  // 300Hz
    break;
  }
}

void CC_PULSES::c_pulses(){
  if(test_config1 && !test_work){ 
    cur_test_config = 1;     
    r_pulses.set_pwm_puls_width(p_config1[EConfigP::pwm_width]);
    r_pulses.set_pwm_puls_pause(p_config1[EConfigP::pwm_pause]);
    r_pulses.set_puls_width(p_config1[EConfigP::puls_width]);
    r_pulses.set_n_config(cur_test_config);
    start(sel_n_bridge);
  }
  if(test_config2 && !test_work){
    cur_test_config = 2;
    r_pulses.set_pwm_puls_width(p_config2[EConfigP::pwm_width]);
    r_pulses.set_pwm_puls_pause(p_config2[EConfigP::pwm_pause]);
    r_pulses.set_puls_width(p_config2[EConfigP::puls_width]);
    r_pulses.set_n_config(cur_test_config);
    start(sel_n_bridge);
  }
  if(test_config3 && !test_work){
    cur_test_config = 3;
    r_pulses.set_pwm_puls_width(p_config3[EConfigP::pwm_width]);
    r_pulses.set_pwm_puls_pause(p_config3[EConfigP::pwm_pause]);
    r_pulses.set_puls_width(p_config3[EConfigP::puls_width]);
    r_pulses.set_n_config(cur_test_config);
    start(sel_n_bridge);
  }
  if(test_config4 && !test_work){ 
    cur_test_config = 4;
    r_pulses.set_pwm_puls_width(p_config4[EConfigP::pwm_width]);
    r_pulses.set_pwm_puls_pause(p_config4[EConfigP::pwm_pause]);
    r_pulses.set_puls_width(p_config4[EConfigP::puls_width]);
    r_pulses.set_n_config(cur_test_config);
    start(sel_n_bridge);
  }
  if(test_config5 && !test_work){ 
    cur_test_config = 5;
    r_pulses.set_pwm_puls_width(p_config5[EConfigP::pwm_width]);
    r_pulses.set_pwm_puls_pause(p_config5[EConfigP::pwm_pause]);
    r_pulses.set_puls_width(p_config5[EConfigP::puls_width]);
    r_pulses.set_n_config(cur_test_config);
    start(sel_n_bridge);
  }
  if(test_work){ 
    if((cur_test_config != 1) && test_config1) {test_config1 = false;}
    if((cur_test_config != 2) && test_config2) {test_config2 = false;}
    if((cur_test_config != 3) && test_config3) {test_config3 = false;}
    if((cur_test_config != 4) && test_config4) {test_config4 = false;}
    if((cur_test_config != 5) && test_config5) {test_config5 = false;}
    
    if((sel_n_bridge != F_U)  && (n_cur_bridge == F_U))  {sel_n_bridge = F_U; } 
    if((sel_n_bridge != B_U)  && (n_cur_bridge == B_U))  {sel_n_bridge = B_U; }
    if((sel_n_bridge != F_V)  && (n_cur_bridge == F_V))  {sel_n_bridge = F_V; }
    if((sel_n_bridge != B_V)  && (n_cur_bridge == B_V))  {sel_n_bridge = B_V; }
    if((sel_n_bridge != F_UF) && (n_cur_bridge == F_UF)) {sel_n_bridge = F_UF;}
  }
  if(test_work && !test_config1 && !test_config2 && !test_config3 && !test_config4 && !test_config5){
    test_work = false;
    cur_test_config = 0;
    r_pulses.set_n_config(cur_test_config);
    r_pulses.all_bridge_pulses_Off();
  }
}
