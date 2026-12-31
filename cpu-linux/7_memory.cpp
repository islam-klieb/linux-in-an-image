#include "cpu.h"
#include "constants.h"
#include <cstring>

void Cpu::checkMemory(uint32_t address, uint32_t size, uint32_t cause) const
{
  if (address < memoryStart || (uint64_t)address - memoryStart + size > memory.size())
  {
    throw Trap{cause, address};
  }
}

bool Cpu::isDevice(uint32_t address) const
{
  return address >= DEVICES_START && address < DEVICES_END;
}

uint32_t Cpu::readMemory(uint32_t address, uint32_t size)
{
  if (isDevice(address))
  {
    if (isTimer(address))
    {
      return readTimer(address);
    }
    return readUart(address);
  }
  if (isScreen(address))
  {
    return readScreen(address, size);
  }

  checkMemory(address, size, CAUSE_LOAD_FAULT);

  uint32_t value = 0;
  memcpy(&value, &memory[address - memoryStart], size);
  return value;
}

void Cpu::writeMemory(uint32_t address, uint32_t value, uint32_t size)
{
  if (isDevice(address))
  {
    if (address == TIMER_COMPARE || address == TIMER_COMPARE + 4)
    {
      writeTimer(address, value);
    }
    else if (address == POWER)
    {
      poweredOff = true;
    }
    else
    {
      writeUart(address, value);
    }
    return;
  }
  if (isScreen(address))
  {
    writeScreen(address, value, size);
    return;
  }

  checkMemory(address, size, CAUSE_STORE_FAULT);

  memcpy(&memory[address - memoryStart], &value, size);
}
