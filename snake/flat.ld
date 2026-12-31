ENTRY(_start)
SECTIONS
{
  _program = 0;
  . = 0x40;
  .text : { *(.start) *(.text*) }
  .rodata : { *(.rodata*) *(.srodata*) }
  .init_array : { __preinit_array_start = .; KEEP(*(.preinit_array*)) __preinit_array_end = .; __bothinit_array_start = __preinit_array_start; __init_array_start = .; KEEP(*(SORT(.init_array.*))) KEEP(*(.init_array*)) __init_array_end = .; __bothinit_array_end = .; }
  .fini_array : { __fini_array_start = .; KEEP(*(.fini_array*)) __fini_array_end = .; }
  .init : { KEEP(*(.init*)) }
  .fini : { KEEP(*(.fini*)) }
  .data : ALIGN(16) { *(.data*) *(.sdata*) }
  .tdata : ALIGN(16) { __tls_start = .; *(.tdata*) }
  .tbss (NOLOAD) : { *(.tbss*) *(.tcommon) }
  . = . + SIZEOF(.tbss);
  .bss (NOLOAD) : ALIGN(16) { *(.sbss*) *(.bss*) *(COMMON) . = ALIGN(16); }
  _end = .;
  /DISCARD/ : { *(.comment) *(.riscv.attributes) *(.eh_frame*) *(.note*) }
}
