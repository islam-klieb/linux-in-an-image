#include "cpu.h"
#include "constants.h"
#include <cstring>
#include <stdexcept>
#include <string>

Cpu::Cpu(uint32_t memorySize, uint32_t memoryStart) : regs{0}, pc(memoryStart), csrs{0}, mode(MODE_MACHINE), reservedAddress(0), hasReservation(false), time(0), timeCompare(UINT64_MAX), memory(memorySize, 0), memoryStart(memoryStart), realMachine(false), sleeping(false), poweredOff(false),
      screen(SCREEN_SIZE, 0), shown(SCREEN_SIZE, 0), screenOn(false), pictures(0)
{
  csrs[MISA] = MISA_RV32IMAU;
}

void Cpu::load(const vector<uint32_t> &program)
{
  if (program.size() * 4 > memory.size())
  {
    throw runtime_error("program is larger than memory");
  }

  memcpy(memory.data(), program.data(), program.size() * 4);
  pc = memoryStart;
}

bool Cpu::step()
{
  if (poweredOff)
  {
    return false;
  }
  if (!realMachine)
  {
    time++;
  }

  if (timerInterrupt())
  {
    pc = enterTrap(CAUSE_TIMER, 0);
  }
  if (sleeping)
  {
    return true;
  }

  try
  {
    return execute(fetch());
  }
  catch (const Trap &trap)
  {
    if (csrs[MTVEC] == 0)
    {
      throw runtime_error("trap " + to_string(trap.cause) + " at pc " + to_string(pc));
    }

    pc = enterTrap(trap.cause, trap.value);
    return true;
  }
}

void Cpu::useRealMachine()
{
  realMachine = true;
}

void Cpu::loadBytes(uint32_t address, const vector<uint8_t> &bytes)
{
  checkMemory(address, bytes.size(), CAUSE_STORE_FAULT);
  memcpy(&memory[address - memoryStart], bytes.data(), bytes.size());
}

void Cpu::setReg(int index, uint32_t value)
{
  regs[index] = value;
}

void Cpu::setTime(uint64_t microseconds)
{
  time = microseconds;
}

void Cpu::pressKey(char key)
{
  keys.push(key);
}

bool Cpu::isSleeping() const
{
  return sleeping;
}

uint32_t Cpu::getReg(int index) const
{
  return regs[index];
}

uint32_t Cpu::getPc() const
{
  return pc;
}
