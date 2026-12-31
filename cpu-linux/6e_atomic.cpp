#include "cpu.h"
#include "constants.h"

void Cpu::executeAtomic(uint32_t inst)
{
  uint32_t rd = (inst >> 7) & 0x1F;
  uint32_t funct3 = (inst >> 12) & 0x7;
  uint32_t address = regs[(inst >> 15) & 0x1F];
  uint32_t b = regs[(inst >> 20) & 0x1F];
  uint32_t operation = inst >> 27;

  if (funct3 != 2)
  {
    throw Trap{CAUSE_ILLEGAL, inst};
  }

  if (operation == 2) // lr.w
  {
    if (address % 4 != 0)
    {
      throw Trap{CAUSE_LOAD_MISALIGNED, address};
    }

    regs[rd] = readMemory(address, 4);
    reservedAddress = address;
    hasReservation = true;
    return;
  }

  if (address % 4 != 0)
  {
    throw Trap{CAUSE_STORE_MISALIGNED, address};
  }
  checkMemory(address, 4, CAUSE_STORE_FAULT);

  if (operation == 3) // sc.w
  {
    bool success = hasReservation && reservedAddress == address;
    if (success)
    {
      writeMemory(address, b, 4);
    }

    regs[rd] = success ? 0 : 1;
    hasReservation = false;
    return;
  }

  uint32_t a = readMemory(address, 4);
  uint32_t result;

  if (operation == 0) // amoadd
  {
    result = a + b;
  }
  else if (operation == 1) // amoswap
  {
    result = b;
  }
  else if (operation == 4) // amoxor
  {
    result = a ^ b;
  }
  else if (operation == 8) // amoor
  {
    result = a | b;
  }
  else if (operation == 12) // amoand
  {
    result = a & b;
  }
  else if (operation == 16) // amomin
  {
    result = (int32_t)a < (int32_t)b ? a : b;
  }
  else if (operation == 20) // amomax
  {
    result = (int32_t)a > (int32_t)b ? a : b;
  }
  else if (operation == 24) // amominu
  {
    result = a < b ? a : b;
  }
  else if (operation == 28) // amomaxu
  {
    result = a > b ? a : b;
  }
  else
  {
    throw Trap{CAUSE_ILLEGAL, inst};
  }

  writeMemory(address, result, 4);
  regs[rd] = a;
}
