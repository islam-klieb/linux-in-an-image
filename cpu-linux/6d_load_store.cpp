#include "cpu.h"
#include "constants.h"

void Cpu::executeLoad(uint32_t inst)
{
  uint32_t rd = (inst >> 7) & 0x1F;
  uint32_t funct3 = (inst >> 12) & 0x7;
  uint32_t rs1 = (inst >> 15) & 0x1F;
  int32_t imm = (int32_t)inst >> 20;

  uint32_t address = regs[rs1] + imm;

  if (funct3 == 0) // lb
  {
    regs[rd] = (int8_t)readMemory(address, 1);
  }
  else if (funct3 == 1) // lh
  {
    regs[rd] = (int16_t)readMemory(address, 2);
  }
  else if (funct3 == 2) // lw
  {
    regs[rd] = readMemory(address, 4);
  }
  else if (funct3 == 4) // lbu
  {
    regs[rd] = readMemory(address, 1);
  }
  else if (funct3 == 5) // lhu
  {
    regs[rd] = readMemory(address, 2);
  }
  else
  {
    throw Trap{CAUSE_ILLEGAL, inst};
  }
}

void Cpu::executeStore(uint32_t inst)
{
  uint32_t funct3 = (inst >> 12) & 0x7;
  uint32_t rs1 = (inst >> 15) & 0x1F;
  uint32_t rs2 = (inst >> 20) & 0x1F;

  int32_t imm = (((int32_t)inst >> 25) * 32) | ((inst >> 7) & 0x1F);
  uint32_t address = regs[rs1] + imm;

  if (funct3 == 0) // sb
  {
    writeMemory(address, regs[rs2], 1);
  }
  else if (funct3 == 1) // sh
  {
    writeMemory(address, regs[rs2], 2);
  }
  else if (funct3 == 2) // sw
  {
    writeMemory(address, regs[rs2], 4);
  }
  else
  {
    throw Trap{CAUSE_ILLEGAL, inst};
  }
}
