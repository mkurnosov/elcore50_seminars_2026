ENTRY(___start)
OUTPUT_ARCH("elcore32")

SECTIONS {
 . = XYRAM_START;
 .xyram :
 {
   *.*(.xyram);
 }
 . = PRAM_START;
 .pram :
  {
   *.*(.pram);
  }

 . = 0x20000000;
 .text :
  {
    *.*(.text);
    . = ALIGN (32 / 8);
  }

 .eh_frame :
  {
    ___eh_frame_start = . ;
    *.*(.eh_frame);
    . = ALIGN (32 / 8);
  }
  ___eh_frame_end = . ;

 .data :
  {
    *.*(.data);
  /* Constructor and destructor tables are in ROM.  */
     ___CTOR_LIST__ = .;
     KEEP (*(.ctors .ctors.*))
     ___CTOR_END__ = .;
     ___DTOR_LIST__ = .;
     KEEP (*(.dtors dtors.*))
     ___DTOR_END__ = .;
    *.*(.rodata .rodata.*);
    *.*(.data.rel .data.rel.*);
    . = ALIGN (32 / 8);
  }

 .bss :
  {
    ___bss_start = . ;
    *(.sbss)
    *(.bss .bss.*);
    . = ALIGN (32 / 8);
  }
  ___bss_end = . ;

 .heap :
  {
   . += 10;
   /* to avoid perf leap in malloc */
   PROVIDE(_end = ALIGN(0x10000));
   __end = . ;

   . += 0x1000000;
   PROVIDE(___stack = ALIGN(8));
  }

 . = 0x30000000;
 .user_section :
  {
   *.*(.user_section);
  }
 }
