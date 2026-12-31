#include "cpu.h"
#include "constants.h"
#include <cstring>

uint32_t Cpu::fetch() const
{
  if (pc % 4 != 0)
  {
    throw Trap{CAUSE_FETCH_MISALIGNED, pc};
  }
  checkMemory(pc, 4, CAUSE_FETCH_FAULT);

  uint32_t inst;
  memcpy(&inst, &memory[pc - memoryStart], 4);
  return inst;
}
