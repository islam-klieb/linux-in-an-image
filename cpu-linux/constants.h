#pragma once
#include <cstdint>

const uint32_t OP_IMM = 0x13;
const uint32_t OP_REG = 0x33;
const uint32_t OP_BRANCH = 0x63;
const uint32_t OP_JAL = 0x6F;
const uint32_t OP_JALR = 0x67;
const uint32_t OP_LOAD = 0x03;
const uint32_t OP_STORE = 0x23;
const uint32_t OP_LUI = 0x37;
const uint32_t OP_AUIPC = 0x17;
const uint32_t OP_ATOMIC = 0x2F;
const uint32_t OP_FENCE = 0x0F;
const uint32_t OP_SYSTEM = 0x73;

const uint32_t INST_ECALL = 0x00000073;
const uint32_t INST_EBREAK = 0x00100073;
const uint32_t INST_MRET = 0x30200073;
const uint32_t INST_WFI = 0x10500073;

const uint32_t MODE_USER = 0;
const uint32_t MODE_MACHINE = 3;

const uint32_t MSTATUS = 0x300;
const uint32_t MISA = 0x301;
const uint32_t MIE = 0x304;
const uint32_t MTVEC = 0x305;
const uint32_t MEPC = 0x341;
const uint32_t MCAUSE = 0x342;
const uint32_t MTVAL = 0x343;
const uint32_t MIP = 0x344;
const uint32_t CYCLE = 0xC00;
const uint32_t TIME = 0xC01;
const uint32_t INSTRET = 0xC02;
const uint32_t CYCLEH = 0xC80;
const uint32_t TIMEH = 0xC81;
const uint32_t INSTRETH = 0xC82;

const uint32_t MISA_RV32IMAU = 0x40101101;

const uint32_t MSTATUS_MIE = 1 << 3;
const uint32_t MSTATUS_MPIE = 1 << 7;
const uint32_t MSTATUS_MPP = 3 << 11;

const uint32_t TIMER_BIT = 1 << 7;

const uint32_t CAUSE_FETCH_MISALIGNED = 0;
const uint32_t CAUSE_FETCH_FAULT = 1;
const uint32_t CAUSE_ILLEGAL = 2;
const uint32_t CAUSE_BREAKPOINT = 3;
const uint32_t CAUSE_LOAD_MISALIGNED = 4;
const uint32_t CAUSE_LOAD_FAULT = 5;
const uint32_t CAUSE_STORE_MISALIGNED = 6;
const uint32_t CAUSE_STORE_FAULT = 7;
const uint32_t CAUSE_ECALL_USER = 8;
const uint32_t CAUSE_ECALL_MACHINE = 11;
const uint32_t CAUSE_TIMER = 0x80000007;

const uint32_t DEVICES_START = 0x10000000;
const uint32_t DEVICES_END = 0x12000000;
const uint32_t POWER = 0x11100000;

const uint32_t SCREEN_WIDTH = 320;
const uint32_t SCREEN_HEIGHT = 200;
const uint32_t SCREEN_START = 0x20000000; // 4 bytes for each pixel: 0x00RRGGBB
const uint32_t SCREEN_SIZE = SCREEN_WIDTH * SCREEN_HEIGHT * 4;
const uint32_t SCREEN_SHOW = SCREEN_START + SCREEN_SIZE; // write 1 = show the picture, 0 = screen off

const uint32_t UART_DATA = 0x10000000;
const uint32_t UART_STATUS = 0x10000005;
const uint32_t UART_READY = 0x60;
const uint32_t UART_HAS_KEY = 0x01;

const uint32_t TIMER_COMPARE = 0x11004000;
const uint32_t TIMER_TIME = 0x1100BFF8;
