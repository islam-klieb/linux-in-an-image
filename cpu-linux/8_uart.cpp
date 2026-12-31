#include "cpu.h"
#include "constants.h"
#include <iostream>

uint32_t Cpu::readUart(uint32_t address)
{
  if (address == UART_STATUS)
  {
    return keys.empty() ? UART_READY : UART_READY | UART_HAS_KEY;
  }
  if (address == UART_DATA && !keys.empty())
  {
    char key = keys.front();
    keys.pop();
    return (uint8_t)key;
  }
  return 0;
}

void Cpu::writeUart(uint32_t address, uint32_t value)
{
  if (address == UART_DATA)
  {
    cout << (char)value << flush;
  }
}
