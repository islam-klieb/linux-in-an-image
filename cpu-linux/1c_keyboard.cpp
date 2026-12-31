#include "keyboard.h"

#ifdef _WIN32

#include <conio.h>
#include <windows.h>

void openKeyboard()
{
}

void closeKeyboard()
{
}

bool readKey(char &key)
{
  if (!_kbhit())
  {
    return false;
  }

  key = (char)_getch();
  return true;
}

void restShortly()
{
  Sleep(1);
}

#else

#include <poll.h>
#include <termios.h>
#include <unistd.h>

static termios oldSettings;

void openKeyboard()
{
  tcgetattr(0, &oldSettings);
  termios settings = oldSettings;
  settings.c_lflag &= ~(ICANON | ECHO);
  tcsetattr(0, TCSANOW, &settings);
}

void closeKeyboard()
{
  tcsetattr(0, TCSANOW, &oldSettings);
}

bool readKey(char &key)
{
  pollfd input = {0, POLLIN, 0};
  if (poll(&input, 1, 0) <= 0)
  {
    return false;
  }
  return read(0, &key, 1) == 1;
}

void restShortly()
{
  usleep(1000);
}

#endif
