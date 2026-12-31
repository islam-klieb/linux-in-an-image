#include "../cpu-linux/cpu.h"
#include <emscripten.h>
#include <memory>

const uint32_t MEMORY_SIZE = 64 * 1024 * 1024;
const uint32_t MEMORY_START = 0x80000000;
const uint32_t DEVICE_TREE = MEMORY_START + 0x03FFC000;
const uint32_t EXTRA_FILES = MEMORY_START + 0x03E00000; // machine.dtb tells Linux about it

static unique_ptr<Cpu> cpu;
static double startTime;

extern "C"
{
  // The page calls this once: put Linux in memory, like runLinux() does.
  EMSCRIPTEN_KEEPALIVE void startMachine(uint8_t *image, int imageSize, uint8_t *tree, int treeSize,
                                         uint8_t *extra, int extraSize)
  {
    cpu.reset();
    cpu = make_unique<Cpu>(MEMORY_SIZE, MEMORY_START);
    cpu->useRealMachine();
    cpu->loadBytes(MEMORY_START, vector<uint8_t>(image, image + imageSize));
    cpu->loadBytes(DEVICE_TREE, vector<uint8_t>(tree, tree + treeSize));
    cpu->loadBytes(EXTRA_FILES, vector<uint8_t>(extra, extra + extraSize));
    cpu->setReg(10, 0);
    cpu->setReg(11, DEVICE_TREE);
    startTime = emscripten_get_now();
  }

  EMSCRIPTEN_KEEPALIVE void pressKey(int key)
  {
    cpu->pressKey((char)key);
  }

  // The screen: the page reads the last finished picture from here.
  EMSCRIPTEN_KEEPALIVE int isScreenOn()
  {
    return cpu->isScreenOn();
  }

  EMSCRIPTEN_KEEPALIVE int pictureCount()
  {
    return cpu->pictureCount();
  }

  EMSCRIPTEN_KEEPALIVE const uint8_t *getPicture()
  {
    return cpu->getPicture().data();
  }

  // The page calls this again and again. 0 = off, 1 = working, 2 = sleeping.
  EMSCRIPTEN_KEEPALIVE int runMachine(double milliseconds)
  {
    double end = emscripten_get_now() + milliseconds;

    while (true)
    {
      double now = emscripten_get_now();
      if (now >= end)
      {
        return 1;
      }

      cpu->setTime((uint64_t)((now - startTime) * 1000));
      for (int i = 0; i < 2000; i++)
      {
        if (!cpu->step())
        {
          return 0;
        }
      }

      if (cpu->isSleeping())
      {
        return 2;
      }
    }
  }
}
