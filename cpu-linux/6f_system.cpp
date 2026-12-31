#include "cpu.h"
#include "constants.h"

uint32_t Cpu::executeSystem(uint32_t inst)
{
  uint32_t funct3 = (inst >> 12) & 0x7;

  if (inst == INST_ECALL)
  {
    return enterTrap(mode == MODE_USER ? CAUSE_ECALL_USER : CAUSE_ECALL_MACHINE, 0);
  }
  if (inst == INST_MRET && mode == MODE_MACHINE)
  {
    return leaveTrap();
  }
  if (inst == INST_WFI)
  {
    sleeping = realMachine;
    return pc + 4;
  }
  if (funct3 == 0 || funct3 == 4)
  {
    throw Trap{CAUSE_ILLEGAL, inst};
  }

  executeCsr(inst);
  return pc + 4;
}

void Cpu::executeCsr(uint32_t inst)
{
  uint32_t rd = (inst >> 7) & 0x1F;
  uint32_t funct3 = (inst >> 12) & 0x7;
  uint32_t rs1 = (inst >> 15) & 0x1F;
  uint32_t csr = inst >> 20;

  uint32_t operation = funct3 & 0x3;

  bool writes = operation == 1 || rs1 != 0;
  bool readOnly = (csr >> 10) == 3;
  uint32_t requiredMode = (csr >> 8) & 0x3;
  if (mode < requiredMode || (writes && readOnly))
  {
    throw Trap{CAUSE_ILLEGAL, inst};
  }

  uint32_t oldValue = readCsr(csr);
  uint32_t value = regs[rs1];
  if (funct3 >= 5) // csrrwi, csrrsi, csrrci
  {
    value = rs1;
  }

  if (operation == 2) // csrrs
  {
    value = oldValue | value;
  }
  else if (operation == 3) // csrrc
  {
    value = oldValue & ~value;
  }

  if (writes && csr != MISA)
  {
    csrs[csr] = value;
  }

  regs[rd] = oldValue;
}

uint32_t Cpu::readCsr(uint32_t csr) const
{
  if (csr == CYCLE || csr == TIME || csr == INSTRET)
  {
    return (uint32_t)time;
  }
  if (csr == CYCLEH || csr == TIMEH || csr == INSTRETH)
  {
    return time >> 32;
  }
  return csrs[csr];
}
