#include "cpu.h"
#include "constants.h"

void Cpu::executeMul(uint32_t inst)
{
  uint32_t rd = (inst >> 7) & 0x1F;
  uint32_t funct3 = (inst >> 12) & 0x7;
  uint32_t a = regs[(inst >> 15) & 0x1F];
  uint32_t b = regs[(inst >> 20) & 0x1F];

  int64_t signedA = (int32_t)a;
  int64_t signedB = (int32_t)b;

  if (funct3 == 0) // mul
  {
    regs[rd] = a * b;
  }
  else if (funct3 == 1) // mulh
  {
    regs[rd] = (signedA * signedB) >> 32;
  }
  else if (funct3 == 2) // mulhsu
  {
    regs[rd] = (signedA * (int64_t)b) >> 32;
  }
  else if (funct3 == 3) // mulhu
  {
    regs[rd] = ((uint64_t)a * b) >> 32;
  }
  else if (funct3 == 4) // div
  {
    regs[rd] = b == 0 ? UINT32_MAX : (uint32_t)(signedA / signedB);
  }
  else if (funct3 == 5) // divu
  {
    regs[rd] = b == 0 ? UINT32_MAX : a / b;
  }
  else if (funct3 == 6) // rem
  {
    regs[rd] = b == 0 ? a : (uint32_t)(signedA % signedB);
  }
  else // remu
  {
    regs[rd] = b == 0 ? a : a % b;
  }
}
