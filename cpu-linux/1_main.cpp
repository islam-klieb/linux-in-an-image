#include "cpu.h"
#include "linux.h"
#include <exception>
#include <iostream>

void runDemo()
{
  vector<uint32_t> program = {
      0x05000093, // addi x1, x0, handler
      0x30509073, // csrrw x0, mtvec, x1
      0x10000A37, // lui x20, 0x10000
      0x11004AB7, // lui x21, 0x11004
      0x1100CB37, // lui x22, 0x1100C
      0x00000B93, // addi x23, x0, 0
      0x00500C13, // addi x24, x0, 5
      0x1F400293, // addi x5, x0, 500
      0x000AA223, // sw x0, 4(x21)
      0x005AA023, // sw x5, 0(x21)
      0x08000313, // addi x6, x0, 128
      0x30432073, // csrrs x0, mie, x6
      0x30046073, // csrrsi x0, mstatus, 8

      // loop:
      0x02E00393, // addi x7, x0, 46
      0x007A0023, // sb x7, 0(x20)
      0x01E00413, // addi x8, x0, 30

      // wait:
      0xFFF40413, // addi x8, x8, -1
      0xFE041EE3, // bne x8, x0, wait
      0xFF8BC6E3, // blt x23, x24, loop
      0x00100073, // ebreak

      // handler:
      0x07C00513, // addi x10, x0, msg

      // print:
      0x00054583, // lbu x11, 0(x10)
      0x00058863, // beq x11, x0, done
      0x00BA0023, // sb x11, 0(x20)
      0x00150513, // addi x10, x10, 1
      0xFF1FF06F, // jal x0, print

      // done:
      0xFF8B2603, // lw x12, -8(x22)
      0x1F460613, // addi x12, x12, 500
      0x00CAA023, // sw x12, 0(x21)
      0x001B8B93, // addi x23, x23, 1
      0x30200073, // mret

      // msg:
      0x6369745B, // "[tic"
      0x000A5D6B, // "k]\n\0"
  };

  Cpu cpu(1024 * 1024);
  cpu.load(program);

  int steps = 0;
  while (cpu.step())
  {
    steps++;
  }

  cout << "steps = " << steps << endl;
}

int main(int argc, char **argv)
{
  if (argc > 1 && string(argv[1]) == "linux")
  {
    try
    {
      runLinux("../linux");
    }
    catch (const exception &error)
    {
      cout << error.what() << endl;
      return 1;
    }
    return 0;
  }

  runDemo();
  return 0;
}
