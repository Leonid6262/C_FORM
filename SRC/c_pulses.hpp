#pragma once

#include "SIFU.hpp"
#include "bool_name.hpp"

class CC_PULSES {
  public:
  CC_PULSES(CSIFU&);
  
  constexpr static unsigned short p_config1[] = {10, 10,  6};
  constexpr static unsigned short p_config2[] = {10, 70, 58};
  constexpr static unsigned short p_config3[] = {25, 25,  6};
  constexpr static unsigned short p_config4[] = {25, 75, 58};
  
  bool test_config1 = false;
  bool test_config2 = false;
  bool test_config3 = false;
  bool test_config4 = false;
  unsigned short cur_test_config = 0;
  
  unsigned short sel_n_bridge = EN_Bridge::F_1;
  unsigned short n_cur_bridge = EN_Bridge::F_1;
  
  void c_pulses();
  
  private:
  CSIFU& sifu;  
  
  bool test_work = false;
  
  void start(unsigned short);
};