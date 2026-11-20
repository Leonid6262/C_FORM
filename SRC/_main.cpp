#include "main.hpp"

void UserStartInit() {}

void main(void) {
  
  CFactory::Peripherals_init();                         // Инициализация периферии
  Priorities::initPriorities();                         // Распределение векторов по группам (файл IntPriority.hpp)

  static auto cpulses = CFactory::createCPulses();              // Тесты ИУ
  static auto menu_navigation = CFactory::createMN(cpulses);    // Пультовый терминал

  while (true) {  
    cpulses.c_pulses(); 
    menu_navigation.get_key();  
  }
  
}
