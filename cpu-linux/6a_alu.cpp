#include "cpu.h"
#include "constants.h"

void Cpu::executeImm(uint32_t inst)
{
  uint32_t rd = (inst >> 7) & 0x1F;
  uint32_t funct3 = (inst >> 12) & 0x7;
  uint32_t rs1 = (inst >> 15) & 0x1F;
  uint32_t funct7 = inst >> 25;

  int32_t imm = (int32_t)inst >> 20;
  uint32_t shift = imm & 0x1F;
  uint32_t a = regs[rs1];

  if (funct3 == 0) // addi
  {
    regs[rd] = a + imm;
  }
  else if (funct3 == 2) // slti
  {
    regs[rd] = (int32_t)a < imm;
  }
  else if (funct3 == 3) // sltiu
  {
    regs[rd] = a < (uint32_t)imm;
  }
  else if (funct3 == 4) // xori
  {
    regs[rd] = a ^ imm;
  }
  else if (funct3 == 6) // ori
  {
    regs[rd] = a | imm;
  }
  else if (funct3 == 7) // andi
  {
    regs[rd] = a & imm;
  }
  else if (funct3 == 1 && funct7 == 0) // slli
  {
    regs[rd] = a << shift;
  }
  else if (funct3 == 5 && funct7 == 0) // srli
  {
    regs[rd] = a >> shift;
  }
  else if (funct3 == 5 && funct7 == 0x20) // srai
  {
    regs[rd] = (int32_t)a >> shift;
  }
  else
  {
    throw Trap{CAUSE_ILLEGAL, inst};
  }
}

void Cpu::executeReg(uint32_t inst)
{
  uint32_t rd = (inst >> 7) & 0x1F;
  uint32_t funct3 = (inst >> 12) & 0x7;
  uint32_t rs1 = (inst >> 15) & 0x1F;
  uint32_t rs2 = (inst >> 20) & 0x1F;
  uint32_t funct7 = inst >> 25;

  uint32_t a = regs[rs1];
  uint32_t b = regs[rs2];
  uint32_t shift = b & 0x1F;

  if (funct7 == 1)
  {
    executeMul(inst);
    return;
  }

  if (funct3 == 0 && funct7 == 0) // add
  {
    regs[rd] = a + b;
  }
  else if (funct3 == 0 && funct7 == 0x20) // sub
  {
    regs[rd] = a - b;
  }
  else if (funct3 == 1 && funct7 == 0) // sll
  {
    regs[rd] = a << shift;
  }
  else if (funct3 == 2 && funct7 == 0) // slt
  {
    regs[rd] = (int32_t)a < (int32_t)b;
  }
  else if (funct3 == 3 && funct7 == 0) // sltu
  {
    regs[rd] = a < b;
  }
  else if (funct3 == 4 && funct7 == 0) // xor
  {
    regs[rd] = a ^ b;
  }
  else if (funct3 == 5 && funct7 == 0) // srl
  {
    regs[rd] = a >> shift;
  }
  else if (funct3 == 5 && funct7 == 0x20) // sra
  {
    regs[rd] = (int32_t)a >> shift;
  }
  else if (funct3 == 6 && funct7 == 0) // or
  {
    regs[rd] = a | b;
  }
  else if (funct3 == 7 && funct7 == 0) // and
  {
    regs[rd] = a & b;
  }
  else
  {
    throw Trap{CAUSE_ILLEGAL, inst};
  }
}
