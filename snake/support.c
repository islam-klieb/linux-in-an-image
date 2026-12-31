// Micro Snake was written for a normal computer with a full C library.
// This file gives it the few things it asks for, on our small Linux.
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>

#define UART (*(volatile char *)0x10000000)

// Ask Linux for a service: a7 = its number, a0.. = what we give it, a0 = the answer.
static long ask(long service, long a, long b, long c, long d, long e)
{
  register long a0 asm("a0") = a;
  register long a1 asm("a1") = b;
  register long a2 asm("a2") = c;
  register long a3 asm("a3") = d;
  register long a4 asm("a4") = e;
  register long a7 asm("a7") = service;
  asm volatile("ecall" : "+r"(a0) : "r"(a1), "r"(a2), "r"(a3), "r"(a4), "r"(a7) : "memory");
  return a0;
}

typedef struct { int64_t seconds, nanoseconds; } Time64;

static int64_t nowMs(void)
{
  Time64 now;
  ask(403, 1, (long)&now, 0, 0, 0);
  return now.seconds * 1000 + (int32_t)now.nanoseconds / 1000000;
}

int gettimeofday(struct timeval *now, void *zone)
{
  int64_t ms = nowMs();
  now->tv_sec = ms / 1000;
  now->tv_usec = ms % 1000 * 1000;
  return 0;
}

// ---- the alarm that moves the snake ----
static void (*onAlarm)(int);
static int64_t alarmAt;

int sigaction(int number, const struct sigaction *action, struct sigaction *old)
{
  if (number == SIGALRM)
  {
    onAlarm = action->sa_handler;
  }
  return 0;
}

int setitimer(int which, const struct itimerval *value, struct itimerval *old)
{
  alarmAt = nowMs() + value->it_value.tv_sec * 1000 + value->it_value.tv_usec / 1000;
  return 0;
}

// ---- keys ----
// Waits for a key. Returns -1 when the time is over first.
static int waitKey(int64_t until)
{
  int64_t left = until - nowMs();
  if (left < 0)
  {
    left = 0;
  }
  struct { int file; short wanted, happened; } input = {0, 1, 0};
  Time64 limit = {left / 1000, left % 1000 * 1000000};
  unsigned char key;
  if (ask(414, (long)&input, 1, (long)&limit, 0, 8) > 0 && ask(63, 0, (long)&key, 1, 0, 0) == 1)
  {
    return key;
  }
  return -1;
}

static int getKey(FILE *file)
{
  int key = waitKey(alarmAt);
  if (key == -1)
  {
    onAlarm(SIGALRM);
    return _FDEV_EOF;
  }
  // An arrow arrives as three letters: escape, [, and A B C or D.
  // The game's own keys are a = up, z = down, p = right, o = left.
  if (key == 27 && waitKey(nowMs() + 20) == '[')
  {
    int arrow = waitKey(nowMs() + 20);
    if (arrow >= 'A' && arrow <= 'D')
    {
      return "azpo"[arrow - 'A'];
    }
  }
  return key;
}

// ---- letters on the screen ----
static int putLetter(char letter, FILE *file)
{
  if (letter == '\n')
  {
    UART = '\r';
  }
  UART = letter;
  return 0;
}

static FILE console = FDEV_SETUP_STREAM(putLetter, getKey, NULL, _FDEV_SETUP_RW);
FILE *const stdin = &console;
FILE *const stdout = &console;
FILE *const stderr = &console;

// The game only uses this to turn typing on the screen off and on.
int system(const char *command)
{
  struct { uint32_t flags[4]; uint8_t rest[44]; } terminal;
  ask(29, 0, 0x5401, (long)&terminal, 0, 0);
  if (strcmp(command, "stty sane") == 0)
  {
    terminal.flags[3] |= 2 | 8;
  }
  else
  {
    terminal.flags[3] &= ~(2 | 8);
  }
  ask(29, 0, 0x5402, (long)&terminal, 0, 0);
  waitKey(nowMs() + 100); // let Linux finish what it was printing
  return 0;
}

// ---- start and end ----
void _exit(int code)
{
  ask(94, code, 0, 0, 0, 0);
  while (1)
  {
  }
}

// The program was built as if it lives at address 0, but Linux puts it wherever there is room.
// build_snake.py leaves a list after the program: every place that holds an address.
static void fixAddresses(void)
{
  extern char _program[], _end[];
  uint32_t start = (uint32_t)_program;
  const uint32_t *list = (const uint32_t *)_end;
  for (uint32_t i = 1; i <= list[0]; i++)
  {
    *(uint32_t *)(start + list[i]) += start;
  }
  asm volatile("fence.i");
}

int main(void);

__attribute__((used)) void startC(void)
{
  fixAddresses();
  exit(main());
}
