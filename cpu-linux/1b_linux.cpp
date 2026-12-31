#include "linux.h"
#include "cpu.h"
#include "keyboard.h"
#include <chrono>
#include <fstream>
#include <iostream>
#include <iterator>
#include <stdexcept>

const uint32_t MEMORY_SIZE = 64 * 1024 * 1024;
const uint32_t MEMORY_START = 0x80000000;
const uint32_t DEVICE_TREE = MEMORY_START + 0x03FFC000;
const uint32_t EXTRA_FILES = MEMORY_START + 0x03E00000; // machine.dtb tells Linux about it

static vector<uint8_t> readFile(const string &path)
{
  ifstream file(path, ios::binary);
  if (!file)
  {
    throw runtime_error("file not found: " + path);
  }
  return vector<uint8_t>((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
}

void runLinux(const string &folder)
{
  Cpu cpu(MEMORY_SIZE, MEMORY_START);
  cpu.useRealMachine();
  cpu.loadBytes(MEMORY_START, readFile(folder + "/Image"));
  cpu.loadBytes(DEVICE_TREE, readFile(folder + "/machine.dtb"));
  cpu.loadBytes(EXTRA_FILES, readFile(folder + "/extra.cpio"));

  cpu.setReg(10, 0);           // a0 = the number of this cpu
  cpu.setReg(11, DEVICE_TREE); // a1 = where the device tree is

  openKeyboard();
  auto start = chrono::steady_clock::now();
  bool running = true;
  int round = 0;

  while (running)
  {
    auto now = chrono::steady_clock::now();
    cpu.setTime(chrono::duration_cast<chrono::microseconds>(now - start).count());

    char key;
    round++;
    if ((cpu.isSleeping() || round % 50 == 0) && readKey(key))
    {
      cpu.pressKey(key);
    }

    for (int i = 0; i < 1000 && running; i++)
    {
      running = cpu.step();
    }

    if (cpu.isSleeping())
    {
      restShortly();
    }
  }

  closeKeyboard();
  cout << "\nmachine is off" << endl;
}
