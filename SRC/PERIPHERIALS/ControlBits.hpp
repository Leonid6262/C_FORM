#pragma once

namespace bg {
  // Биты физических связей GPIO 
  static constexpr unsigned int SUM0 = 3;               // Port1:3 PWM0:2
  static constexpr unsigned int SUM1 = 5;               // Port1:5 PWM0:3
  static constexpr unsigned int SUM3 = 25;              // Port1:25
  static constexpr unsigned int SUM4 = 28;              // Port1:25
  static constexpr unsigned int FIRST_PULS_PORT_U = 16;   // 1-й импульс в порту U-шестёрки
  static constexpr unsigned int FIRST_PULS_PORT_V = 24;   // 1-й импульс в порту V-шестёрки
  static constexpr unsigned int OFF_PULSES_U = 0x3F<<FIRST_PULS_PORT_U; // Все импульсы управления U-шестёрки
  static constexpr unsigned int OFF_PULSES_V = 0x3F<<FIRST_PULS_PORT_V; // Все импульсы управления U-шестёрки
  
  static constexpr unsigned short Pin1 = 0;
}

namespace bf {
  // Биты управления функциями GPIO 
  static constexpr unsigned int IOCON_U0_TXD  = 0x1;  
  static constexpr unsigned int IOCON_U0_RXD  = 0x1;
  static constexpr unsigned int IOCON_PULL_UP = 0x10;
}

namespace bUART {  
  enum RegisterFlags {
    THRE         = 1UL << 5,
    RDR          = 1UL << 0,
    DCTRL        = 1UL << 4,
    OINV         = 1UL << 5,
    LCR_DLAB_ON  = 0x80,        // b7-DLAB 
    LCR_DLAB_OFF = 0x03,        // Чётность откл., 1-стоп бит, символ 8 бит
    FIFOEN       = 0x07,        // b2-очистка TXFIFO, b1-очистка RXFIFO, b0-вкл FIFO
    TXEN         = 1UL << 7     // Разрешение передачи
  }; 
}
  