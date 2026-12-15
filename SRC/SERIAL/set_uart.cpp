#include "set_uart.hpp"

LPC_UART_TypeDef* CSET_UART::configure(EUartInstance UN) { 
  LPC_UART_TypeDef* UART = nullptr;

  switch (UN) {
    case EUartInstance::UART_2:
      break;
  case EUartInstance::UART_0:
      UART = P::UART0;  
      //UART->RS485CTRL = bUART::DCTRL;           // Автоматическое переключение OE
      //UART->RS485CTRL |= bUART::OINV;           // Инверсия OE
      /* Настройка частоты */
      UART->TER = 0x00;                         // Запрет передачи на момент настройки
      UART->LCR = bUART::LCR_DLAB_ON;           // DLAB вкл.
      
      UART->DLM = baud_19200.DLM;
      UART->DLL = baud_19200.DLL;
      UART->FDR = baud_19200.FDR;   
    break;
  }
  UART->IER = 0;
  UART->LCR = bUART::LCR_DLAB_OFF;  // b7 - DLAB откл., чётность откл., 1-стоп бит, символ 8бит
  UART->FCR = bUART::FIFOEN;        // FIFO. b2-очистка TXFIFO, b1-очистка RXFIFO, b0-вкл FIFO
  UART->TER = bUART::TXEN;          // Разрешение передачи
  while (UART->LSR & bUART::RDR) {
    unsigned int tmp = UART->RBR;  // Очистка приёмника
  }
  while (!(UART->LSR & bUART::THRE)) {};  // Очистка передатчика
  
  return UART;
}
