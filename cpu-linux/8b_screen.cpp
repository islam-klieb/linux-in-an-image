#include "cpu.h"
#include "constants.h"
#include <cstring>

bool Cpu::isScreen(uint32_t address) const
{
  return address >= SCREEN_START && address < SCREEN_SHOW + 4;
}

uint32_t Cpu::readScreen(uint32_t address, uint32_t size) const
{
  uint32_t value = 0;
  if (address < SCREEN_SHOW)
  {
    memcpy(&value, &screen[address - SCREEN_START], size);
  }
  return value;
}

void Cpu::writeScreen(uint32_t address, uint32_t value, uint32_t size)
{
  if (address < SCREEN_SHOW)
  {
    memcpy(&screen[address - SCREEN_START], &value, size);
  }
  else if (address == SCREEN_SHOW)
  {
    screenOn = value != 0;
    shown = screen;
    pictures++;
  }
}

bool Cpu::isScreenOn() const
{
  return screenOn;
}

uint32_t Cpu::pictureCount() const
{
  return pictures;
}

const vector<uint8_t> &Cpu::getPicture() const
{
  return shown;
}
