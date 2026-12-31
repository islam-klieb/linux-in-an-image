<h1 align="center">Linux in an image</h1>

<p align="center">
  You open a picture. Inside it there is a web page. Inside the page there is a CPU.<br>
  Inside the CPU there is Linux, and you can type in it.
</p>

<p align="center"><b>By Islam-klieb</b>, Egypt, 2026</p>

<p align="center"><a href="https://islam-klieb.github.io/linux-in-an-image/"><b>Start it in your browser</b></a></p>

<p align="center">
  <img src="docs/demo.gif" width="760" alt="The picture is opened as a web page, Linux boots, and a few commands are typed">
</p>

|             1.7 MB             |         59          |       61 of 61        | about 1,300  |
| :----------------------------: | :-----------------: | :-------------------: | :----------: |
| the whole computer, in one PNG | RISC-V instructions | official tests passed | lines of C++ |

**Contents:** [Try it](#try-it) · [The goal](#the-goal) · [Inside the picture](#inside-the-picture) ·
[The sheet](#the-sheet) · [The journey of one instruction](#the-journey-of-one-instruction) ·
[How a CPU becomes a computer](#how-a-cpu-becomes-a-computer) · [How a picture runs Linux](#how-a-picture-runs-linux) ·
[What it can run](#what-it-can-run) ·
[Problems worth telling](#problems-worth-telling) · [Build it](#build-it) · [Credits](#credits)

## Try it

1. Take a copy of [`web/linux.png`](web/linux.png).
2. Rename the copy to `linux.html`.
3. Open it in a browser.

Nothing to install, and no internet needed. When Linux is ready, type:

| Command             | What you get                       |
| ------------------- | ---------------------------------- |
| `about`             | the story of the project           |
| `snake`             | a small game                       |
| `uname -a`          | proof that this is Linux on RISC-V |
| `ls /`, `ps`, `top` | look around                        |
| `poweroff`          | switch the machine off             |

> Send the picture as a file, not as a photo. Chat apps shrink photos, and Linux does not survive that.

## The goal

Build a CPU from zero in C++, strong enough to run a real operating system, and hide the whole thing inside one
image under 2 MB.

It is a CPU **emulator**: a program that does what the hardware would do. It reads the same bytes, follows the same
rules, and Linux cannot tell the difference.

## Inside the picture

<p align="center">
  <img src="docs/machine.png" width="860" alt="A PNG holds a web page, the page holds the CPU, and the CPU is connected to memory, a timer, a UART and a screen">
</p>

## The sheet

A CPU is a promise to follow a list of instructions exactly. The list I followed is **RISC-V, RV32IMA**, using the
[RISC-V instruction reference](https://msyksphinz-self.github.io/riscv-isadoc/html/rvi.html). I took it one family
at a time.

| Family | Instructions | What it gives the CPU              | Files                              |
| ------ | :----------: | ---------------------------------- | ---------------------------------- |
| **I**  |      40      | arithmetic, jumps, load and store  | `6a_alu` `6c_jump` `6d_load_store` |
| **M**  |      8       | multiply and divide                | `6b_mul`                           |
| **A**  |      11      | read and change memory in one step | `6e_atomic`                        |

An operating system needs more than arithmetic. It has to stay in control when a program makes a mistake or asks for
something. That part is in `6f_system` and `9_trap`.

## The journey of one instruction

The files in `cpu-linux` are numbered in the order an instruction passes through them. Here is
`addi x2, x0, 7`, which puts the number 7 in register x2.

In memory it is only a number: `0x00700113`.

```
 0000 0000 0111 | 00000 | 000 | 00010 | 0010011
        7       |  x0   | add |  x2   | family
```

| Step      | File       | What happens                                                  |
| --------- | ---------- | ------------------------------------------------------------- |
| Fetch     | `4_fetch`  | read 4 bytes from the address in PC                           |
| Decode    | `5_decode` | the last 7 bits say which family it is, so it goes to the ALU |
| Execute   | `6a_alu`   | x2 = x0 + 7                                                   |
| Update PC | `5_decode` | PC = PC + 4, and start again                                  |

Booting Linux is this loop, many millions of times.

## How a CPU becomes a computer

A CPU alone can only count. The rest of the machine is reached through **addresses**: a program stores a value at an
address, and `7_memory` decides who receives it.

| Address      | Who answers       | What it does                                 |
| ------------ | ----------------- | -------------------------------------------- |
| `0x80000000` | memory, 64 MB     | Linux is copied here before the first step   |
| `0x10000000` | UART              | a letter written here appears on your screen |
| `0x11004000` | timer             | the moment when Linux wants to be woken up   |
| `0x11100000` | power             | writing here switches the machine off        |
| `0x20000000` | screen, 320 x 200 | a colour written here lights one pixel       |

The CPU does not know that a screen or a keyboard exists. It only runs a normal store instruction.

## How a picture runs Linux

A PNG file is a list of chunks. One of them can hold text, and there the whole web page is hidden.

```
linux.png
  signature
  header
  text chunk     <-  the web page: CPU, Linux, terminal, all compressed
  picture data   <-  what you see
```

- A picture viewer skips the text and shows the picture.
- A browser skips what it does not understand, finds the page, and runs it.

Same bytes, two readers. The name of the file decides who opens it.

## What it can run

Think of a small computer from the early 1990s, with a modern Linux on it.

| It runs                                     | It is too small for                                 |
| ------------------------------------------- | --------------------------------------------------- |
| Linux 6.8, its shell, scripts and tools     | games that need a graphics card                     |
| small C and C++ programs built for this CPU | web browsers, and anything that needs a network     |
| 2D and early 3D games from the 1990s        | Windows programs, and programs built for other CPUs |

I tried two real games on this CPU while building it, to see how far it goes. They are not included here.

| Game          | How it ran                                                                                   |
| ------------- | -------------------------------------------------------------------------------------------- |
| DOOM (1993)   | about 30 pictures a second, drawn with letters                                               |
| Tyrian (1995) | about 35 pictures a second at 320 x 200, on a test version with more memory and game buttons |

The numbers behind that:

|           |                                                                                |
| --------- | ------------------------------------------------------------------------------ |
| Speed     | about 100 million instructions a second in a terminal, measured on one machine |
| Memory    | 64 MB                                                                          |
| CPU       | one core, 32 bits, no memory management unit, no hardware for decimal numbers  |
| Devices   | keyboard, text, timer, a 320 x 200 screen in the browser                       |
| Not there | sound, network, disk: files you create disappear when you close the page       |

## Problems worth telling

**One byte instead of four.** `uint32_t inst = memory[pc];` compiles without a word and reads only one byte of the
instruction. The CPU then runs nonsense. An instruction is four bytes, so it needs `memcpy`.

**An address that wraps around.** `address + size` can pass the 32-bit limit and come back as a small number that
looks safe. The check is done in 64 bits.

**Time that is not real.** At first the timer counted steps. Linux wants microseconds, so the machine now follows a
real clock, and it sleeps when Linux has nothing to do.

**Programs that do not know where they live.** This CPU has no memory management unit, so Linux puts a program
wherever there is room. The game fixes its own addresses before its first line runs.

## Build it

The CPU, in a terminal:

```
cd cpu-linux
g++ -std=c++17 -O2 *.cpp -o cpu
./cpu linux
```

The picture (needs [Emscripten](https://emscripten.org) and Python):

```
cd web
sh build.sh
```

<details>
<summary><b>Folders</b></summary>

| Folder      | What is in it                                                                 |
| ----------- | ----------------------------------------------------------------------------- |
| `cpu-linux` | the CPU and the machine around it                                             |
| `linux`     | the Linux image, the description of the machine, and the files I add to Linux |
| `web`       | the page, the terminal, and the script that packs everything into the PNG     |
| `snake`     | the game, and the small layer that connects it to this Linux                  |
| `docs`      | the pictures on this page                                                     |

</details>

Tested in Chromium, and in a terminal on Windows and Linux.

## Credits

**Built by me:** the CPU, the machine around it, the page, and the packing into a picture. An AI assistant (Claude)
helped me with the parts I was meeting for the first time or that were outside my experience, including writing code
for them.

**Ready parts that run on top:**

| Part      | Source                                                                                 |
| --------- | -------------------------------------------------------------------------------------- |
| Linux 6.8 | a ready image from [mini-rv32ima](https://github.com/cnlohr/mini-rv32ima) by CNLohr    |
| Snake     | [Micro Snake](https://github.com/troglobit/snake) by Simon Huggins and Joachim Nilsson |
| Terminal  | [xterm.js](https://xtermjs.org)                                                        |

---

<p align="center"><b>Islam-klieb</b></p>
