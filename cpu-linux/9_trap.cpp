#include "cpu.h"
#include "constants.h"

uint32_t Cpu::enterTrap(uint32_t cause, uint32_t value)
{
  csrs[MEPC] = pc;
  csrs[MCAUSE] = cause;
  csrs[MTVAL] = value;

  bool enabled = csrs[MSTATUS] & MSTATUS_MIE;
  csrs[MSTATUS] &= ~(MSTATUS_MIE | MSTATUS_MPIE | MSTATUS_MPP);
  csrs[MSTATUS] |= mode << 11;
  if (enabled)
  {
    csrs[MSTATUS] |= MSTATUS_MPIE;
  }

  mode = MODE_MACHINE;
  hasReservation = false;
  return csrs[MTVEC] & ~3u;
}

uint32_t Cpu::leaveTrap()
{
  bool enabled = csrs[MSTATUS] & MSTATUS_MPIE;
  bool toMachine = csrs[MSTATUS] & MSTATUS_MPP;
  mode = toMachine ? MODE_MACHINE : MODE_USER;

  csrs[MSTATUS] &= ~(MSTATUS_MIE | MSTATUS_MPP);
  csrs[MSTATUS] |= MSTATUS_MPIE;
  if (enabled)
  {
    csrs[MSTATUS] |= MSTATUS_MIE;
  }

  return csrs[MEPC];
}
