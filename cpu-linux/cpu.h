#pragma once
#include <cstdint>
#include <queue>
#include <vector>
using namespace std;

struct Trap
{
  uint32_t cause;
  uint32_t value;
};

class Cpu
{
private:
  uint32_t regs[32];
  uint32_t pc;
  uint32_t csrs[4096];
  uint32_t mode;
  uint32_t reservedAddress;
  bool hasReservation;
  uint64_t time;
  uint64_t timeCompare;
  vector<uint8_t> memory;
  uint32_t memoryStart;

  bool realMachine;
  bool sleeping;
  bool poweredOff;
  queue<char> keys;

  vector<uint8_t> screen; // the picture the program is drawing now
  vector<uint8_t> shown;  // the last finished picture
  bool screenOn;
  uint32_t pictures;

  // 4_fetch.cpp
  uint32_t fetch() const;

  // 5_decode.cpp
  bool execute(uint32_t inst);

  // 6a_alu.cpp
  void executeImm(uint32_t inst);
  void executeReg(uint32_t inst);

  // 6b_mul.cpp
  void executeMul(uint32_t inst);

  // 6c_jump.cpp
  uint32_t executeBranch(uint32_t inst) const;
  uint32_t executeJal(uint32_t inst);
  uint32_t executeJalr(uint32_t inst);

  // 6d_load_store.cpp
  void executeLoad(uint32_t inst);
  void executeStore(uint32_t inst);

  // 6e_atomic.cpp
  void executeAtomic(uint32_t inst);

  // 6f_system.cpp
  uint32_t executeSystem(uint32_t inst);
  void executeCsr(uint32_t inst);
  uint32_t readCsr(uint32_t csr) const;

  // 9_trap.cpp
  uint32_t enterTrap(uint32_t cause, uint32_t value);
  uint32_t leaveTrap();

  // 3_timer.cpp
  bool timerInterrupt();
  bool isTimer(uint32_t address) const;
  uint32_t readTimer(uint32_t address) const;
  void writeTimer(uint32_t address, uint32_t value);

  // 8_uart.cpp
  uint32_t readUart(uint32_t address);
  void writeUart(uint32_t address, uint32_t value);

  // 7_memory.cpp
  void checkMemory(uint32_t address, uint32_t size, uint32_t cause) const;
  bool isScreen(uint32_t address) const;              // 8b_screen.cpp
  uint32_t readScreen(uint32_t address, uint32_t size) const;
  void writeScreen(uint32_t address, uint32_t value, uint32_t size);
  bool isDevice(uint32_t address) const;
  uint32_t readMemory(uint32_t address, uint32_t size);
  void writeMemory(uint32_t address, uint32_t value, uint32_t size);

public:
  // 2_cpu.cpp
  Cpu(uint32_t memorySize, uint32_t memoryStart = 0);

  void load(const vector<uint32_t> &program);
  bool step();

  void useRealMachine();
  void loadBytes(uint32_t address, const vector<uint8_t> &bytes);
  void setReg(int index, uint32_t value);
  void setTime(uint64_t microseconds);
  void pressKey(char key);
  bool isSleeping() const;
  bool isScreenOn() const;
  uint32_t pictureCount() const;
  const vector<uint8_t> &getPicture() const;

  uint32_t getReg(int index) const;
  uint32_t getPc() const;
};
