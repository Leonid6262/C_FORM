#pragma once

class CModbusDataProxy {
  
public:  
  static CModbusDataProxy& getInstance() {
    static CModbusDataProxy instance;
    return instance;
  }
  
  struct Register {
    unsigned short value;       // Данные
    bool isWritable;            // Права доступа
  };
  
  static constexpr unsigned short QFields = 4;  // Количество регистров ModBus
  Register registers[QFields];
  bool isDirty = false;
  
  enum ERegisters {
    Sum,
    Fors,
    PWM_conf,
    State
  };
  
  static constexpr unsigned short SaveCode = 0xAA55;
  
private:
  CModbusDataProxy() {
    // Инициализация прав доступа
    registers[Sum]              = {0, true}; // RW
    registers[Fors]             = {0, true}; // RW
    registers[PWM_conf]         = {0, true}; // RW
    registers[State]            = {0, true}; // RW
  }
  CModbusDataProxy(const CModbusDataProxy&) = delete;
  CModbusDataProxy& operator=(const CModbusDataProxy&) = delete;   
  
};




