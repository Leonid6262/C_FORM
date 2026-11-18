#include "main.hpp"

void UserStartInit() {}

void main(void) {
  
  CFactory::Peripherals_init();                         // Инициализация периферии
  Priorities::initPriorities();                         // Распределение векторов по группам. см. в файле IntPriority.h  
  CFactory::load_settings();                            // Загрузка уставок (RAM <- EEPROM) 
  
  static auto cpulses = CFactory::createCPulses();              // Тесты ИУ
  static auto menu_navigation = CFactory::createMN(cpulses);    // Пультовый терминал
  CFactory::control_set(menu_navigation);                       // При ошибке КС требуется зпись дефолтных уставок   
  
   
  while (true) {       
    menu_navigation.get_key();
    cpulses.c_pulses();
  }
}
