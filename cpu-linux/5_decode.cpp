#include "cpu.h"
#include "constants.h"

bool Cpu::execute(uint32_t inst)
{
  uint32_t opcode = inst & 0x7F;
  uint32_t rd = (inst >> 7) & 0x1F;
  uint32_t nextPc = pc + 4;

  if (opcode == OP_IMM)
  {
    executeImm(inst);
  }
  else if (opcode == OP_REG)
  {
    executeReg(inst);
  }
  else if (opcode == OP_BRANCH)
  {
    nextPc = executeBranch(inst);
  }
  else if (opcode == OP_JAL)
  {
    nextPc = executeJal(inst);
  }
  else if (opcode == OP_JALR)
  {
    nextPc = executeJalr(inst);
  }
  else if (opcode == OP_LOAD)
  {
    executeLoad(inst);
  }
  else if (opcode == OP_STORE)
  {
    executeStore(inst);
  }
  else if (opcode == OP_LUI)
  {
    regs[rd] = inst & 0xFFFFF000;
  }
  else if (opcode == OP_AUIPC)
  {
    regs[rd] = pc + (inst & 0xFFFFF000);
  }
  else if (opcode == OP_ATOMIC)
  {
    executeAtomic(inst);
  }
  else if (opcode == OP_FENCE)
  {
    // one core, nothing to synchronize
  }
  else if (inst == INST_EBREAK)
  {
    if (realMachine)
    {
      throw Trap{CAUSE_BREAKPOINT, pc};
    }
    return false;
  }
  else if (opcode == OP_SYSTEM)
  {
    nextPc = executeSystem(inst);
  }
  else
  {
    throw Trap{CAUSE_ILLEGAL, inst};
  }

  regs[0] = 0;
  pc = nextPc;
  return true;
}
