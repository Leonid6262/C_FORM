#include "main.hpp"

void UserStartInit() {}

void main(void) {
  
  CFactory::Peripherals_init();                         // Инициализация периферии
  Priorities::initPriorities();                         // Распределение векторов по группам (файл IntPriority.hpp)
  
  static auto cpulses = CFactory::createCPulses();              // Тесты ИУ
  static auto* mb_slave = CFactory::create_MBslave();            // ModBus slave 
  static auto* menu_navigation = CFactory::createMN(cpulses);    // Пультовый терминал
  
  while (true) {     
    cpulses.c_pulses();   
    if(CFactory::get_Uart0Mode() == EUart0Mode::Modbus){  
      mb_slave->monitor();               // Мониторинг запросов по ModBus
    }else{
      menu_navigation->get_key();        // Работа с ПТ
    }        
  } 
}
