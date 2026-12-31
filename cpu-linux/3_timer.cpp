#include "cpu.h"
#include "constants.h"

bool Cpu::timerInterrupt()
{
  if (time >= timeCompare)
  {
    csrs[MIP] |= TIMER_BIT;
  }
  else
  {
    csrs[MIP] &= ~TIMER_BIT;
  }

  if (csrs[MIP] & csrs[MIE])
  {
    sleeping = false;
  }

  bool allowed = mode == MODE_USER || (csrs[MSTATUS] & MSTATUS_MIE);
  bool pending = csrs[MIP] & csrs[MIE] & TIMER_BIT;
  return allowed && pending;
}

bool Cpu::isTimer(uint32_t address) const
{
  bool isTime = address == TIMER_TIME || address == TIMER_TIME + 4;
  bool isCompare = address == TIMER_COMPARE || address == TIMER_COMPARE + 4;
  return isTime || isCompare;
}

uint32_t Cpu::readTimer(uint32_t address) const
{
  if (address == TIMER_TIME)
  {
    return (uint32_t)time;
  }
  if (address == TIMER_TIME + 4)
  {
    return time >> 32;
  }
  if (address == TIMER_COMPARE)
  {
    return (uint32_t)timeCompare;
  }

  return timeCompare >> 32;
}

void Cpu::writeTimer(uint32_t address, uint32_t value)
{
  if (address == TIMER_COMPARE)
  {
    timeCompare = (timeCompare & 0xFFFFFFFF00000000) | value;
  }
  else
  {
    timeCompare = (timeCompare & 0xFFFFFFFF) | ((uint64_t)value << 32);
  }
}
