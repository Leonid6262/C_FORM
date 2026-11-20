#include "c_pulses.hpp"

CC_PULSES::CC_PULSES(CSIFU& sifu) : sifu(sifu){
  sifu.init_and_start(p_config1[0], p_config1[1], p_config1[2]);
}

void CC_PULSES::start(unsigned short bridge){
  test_work = true;
  n_cur_bridge = bridge;
  switch (bridge){
  case EN_Bridge::F_1:
    sifu.forward_F1_bridge_pulses_On(!with_fors);     
    break; 
  case EN_Bridge::F_1F:
    sifu.forward_F1_bridge_pulses_On(with_fors);     
    break; 
  case EN_Bridge::B_1:
    sifu.back_B1_bridge_pulses_On();
    break;
  case EN_Bridge::F_2:
    sifu.forward_F2_bridge_pulses_On(); 
    break;
  case EN_Bridge::B_2:
    sifu.back_B2_bridge_pulses_On();
    break;
  }
}

void CC_PULSES::c_pulses(){
  if(test_config1 && !test_work){ 
    cur_test_config = 1;     
    sifu.set_pwm_puls_width(p_config1[0]);
    sifu.set_pwm_puls_pause(p_config1[1]);
    sifu.set_puls_width(p_config1[2]);
    start(sel_n_bridge);
  }
  if(test_config2 && !test_work){
    cur_test_config = 2;
    sifu.set_pwm_puls_width(p_config2[0]);
    sifu.set_pwm_puls_pause(p_config2[1]);
    sifu.set_puls_width(p_config2[2]);
    start(sel_n_bridge);
  }
  if(test_config3 && !test_work){
    cur_test_config = 3;
    sifu.set_pwm_puls_width(p_config3[0]);
    sifu.set_pwm_puls_pause(p_config3[1]);
    sifu.set_puls_width(p_config3[2]);
    start(sel_n_bridge);
  }
  if(test_config4 && !test_work){ 
    cur_test_config = 4;
    sifu.set_pwm_puls_width(p_config4[0]);
    sifu.set_pwm_puls_pause(p_config4[1]);
    sifu.set_puls_width(p_config4[2]);
    start(sel_n_bridge);
  }
  if(test_work){ 
    if((cur_test_config != 1) && test_config1) {test_config1 = false;}
    if((cur_test_config != 2) && test_config2) {test_config2 = false;}
    if((cur_test_config != 3) && test_config3) {test_config3 = false;}
    if((cur_test_config != 4) && test_config4) {test_config4 = false;}

    if((sel_n_bridge != F_1)  && (n_cur_bridge == F_1))  {sel_n_bridge = F_1; } 
    if((sel_n_bridge != B_1)  && (n_cur_bridge == B_1))  {sel_n_bridge = B_1; }
    if((sel_n_bridge != F_2)  && (n_cur_bridge == F_2))  {sel_n_bridge = F_2; }
    if((sel_n_bridge != B_2)  && (n_cur_bridge == B_2))  {sel_n_bridge = B_2; }
    if((sel_n_bridge != F_1F) && (n_cur_bridge == F_1F)) {sel_n_bridge = F_1F;}
  }
  if(test_work && !test_config1 && !test_config2 && !test_config3 && !test_config4){
    test_work = false;
    cur_test_config = 0;
    sifu.all_bridge_pulses_Off();
  }
}
