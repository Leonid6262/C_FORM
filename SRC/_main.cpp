#include "main.hpp"

void UserStartInit() {}

void main(void) {
  
  CFactory::Peripherals_init();                         // Инициализация периферии
  Priorities::initPriorities();                         // Распределение векторов по группам (файл IntPriority.hpp)
  
  static auto test_mb = CFactory::createTMB();          // Тесты ИУ по MB
  static auto mb_slave = CFactory::create_MBslave();    // ModBus slave 
  
  while (true) {            
    mb_slave.monitor();               // Мониторинг запросов по ModBus
    test_mb.c_pulses();
  } 
}
