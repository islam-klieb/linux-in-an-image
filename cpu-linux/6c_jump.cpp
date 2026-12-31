#include "cpu.h"
#include "constants.h"

uint32_t Cpu::executeBranch(uint32_t inst) const
{
  uint32_t funct3 = (inst >> 12) & 0x7;
  uint32_t rs1 = (inst >> 15) & 0x1F;
  uint32_t rs2 = (inst >> 20) & 0x1F;

  uint32_t offset = ((inst >> 8) & 0xF) << 1;
  offset |= ((inst >> 25) & 0x3F) << 5;
  offset |= ((inst >> 7) & 0x1) << 11;
  if (inst >> 31)
  {
    offset |= 0xFFFFF000;
  }

  uint32_t a = regs[rs1];
  uint32_t b = regs[rs2];
  bool jump = false;

  if (funct3 == 0) // beq
  {
    jump = a == b;
  }
  else if (funct3 == 1) // bne
  {
    jump = a != b;
  }
  else if (funct3 == 4) // blt
  {
    jump = (int32_t)a < (int32_t)b;
  }
  else if (funct3 == 5) // bge
  {
    jump = (int32_t)a >= (int32_t)b;
  }
  else if (funct3 == 6) // bltu
  {
    jump = a < b;
  }
  else if (funct3 == 7) // bgeu
  {
    jump = a >= b;
  }
  else
  {
    throw Trap{CAUSE_ILLEGAL, inst};
  }

  if (jump)
  {
    return pc + offset;
  }
  return pc + 4;
}

uint32_t Cpu::executeJal(uint32_t inst)
{
  uint32_t rd = (inst >> 7) & 0x1F;

  uint32_t offset = ((inst >> 21) & 0x3FF) << 1;
  offset |= ((inst >> 20) & 0x1) << 11;
  offset |= ((inst >> 12) & 0xFF) << 12;
  if (inst >> 31)
  {
    offset |= 0xFFF00000;
  }

  regs[rd] = pc + 4;
  return pc + offset;
}

uint32_t Cpu::executeJalr(uint32_t inst)
{
  uint32_t rd = (inst >> 7) & 0x1F;
  uint32_t funct3 = (inst >> 12) & 0x7;
  uint32_t rs1 = (inst >> 15) & 0x1F;
  int32_t imm = (int32_t)inst >> 20;

  if (funct3 != 0)
  {
    throw Trap{CAUSE_ILLEGAL, inst};
  }

  uint32_t target = (regs[rs1] + imm) & ~1u;
  regs[rd] = pc + 4;
  return target;
}
