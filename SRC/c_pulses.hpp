#pragma once

#include "pulses.hpp"
#include "bool_name.hpp"

class CC_PULSES {
  public:
  CC_PULSES(CPULSES&);  
  void c_pulses();
  
  inline unsigned short* getPointerSelNbridge() { return &sel_n_bridge; }
  
  inline bool*  getPointerTestC1()   { return &test_config1; }
  inline bool*  getPointerTestC2()   { return &test_config2; }
  inline bool*  getPointerTestC3()   { return &test_config3; }
  inline bool*  getPointerTestC4()   { return &test_config4; }
  inline bool*  getPointerTestC5()   { return &test_config5; }
  
  private:
  CPULSES& r_pulses;  
  
  bool test_config1 = false;
  bool test_config2 = false;
  bool test_config3 = false;
  bool test_config4 = false;
  bool test_config5 = false;
  
  unsigned short cur_test_config = 0;
    
  bool test_work = false;
  unsigned short sel_n_bridge = EN_Bridge::F_U;
  unsigned short n_cur_bridge = EN_Bridge::F_U;
     
  void start(unsigned short);
    
  constexpr static unsigned short p_config1[] = {10, 10,  6};
  constexpr static unsigned short p_config2[] = {10, 70, 58};
  constexpr static unsigned short p_config3[] = {25, 25,  6};
  constexpr static unsigned short p_config4[] = {25, 75, 58};
  constexpr static unsigned short p_config5[] = {25, 50,  9};
  
  constexpr static bool with_fors = true;
  
};