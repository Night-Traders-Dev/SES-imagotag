/* Linker script for SES-imagotag E300 (Qualcomm QCC710)
 * 
 * Memory layout based on estimated QCC710 specifications:
 *   Flash:  512KB (0x00000000 - 0x0007FFFF)
 *   RAM:    128KB (0x20000000 - 0x2001FFFF)
 *
 * Note: Actual memory sizes will be determined through hardware analysis.
 */

MEMORY
{
    /* Flash Memory - Non-volatile storage */
    FLASH (rx)      : ORIGIN = 0x00000000, LENGTH = 512K
    
    /* Bootloader Region (first 64KB of flash) */
    BOOTLOADER (rx) : ORIGIN = 0x00000000, LENGTH = 64K
    
    /* Application Region (remaining flash) */
    APP_FLASH (rx)  : ORIGIN = 0x00010000, LENGTH = 448K
    
    /* RAM Memory - Volatile storage */
    RAM (rwx)       : ORIGIN = 0x20000000, LENGTH = 128K
}

/* Entry Point */
ENTRY(Reset_Handler)

/* Highest address of the user mode stack */
_estack = ORIGIN(RAM) + LENGTH(RAM);    /* End of RAM */

/* Heap and stack sizes */
_Min_Heap_Size = 0x2000;    /* Required amount of heap: 8KB */
_Min_Stack_Size = 0x2000;   /* Required amount of stack: 8KB */

/* Define output sections */
SECTIONS
{
    /* ============ BOOTLOADER REGION ============ */
    
    /* The bootloader vector table goes at the very beginning of flash */
    .bootloader_vectors :
    {
        . = ALIGN(4);
        KEEP(*(.bootloader_vectors)) /* Bootloader vector table */
        . = ALIGN(4);
    } >BOOTLOADER
    
    /* Bootloader code and data */
    .bootloader.text :
    {
        . = ALIGN(4);
        *(.bootloader.text*)          /* Bootloader code */
        *(.bootloader.rodata*)        /* Bootloader read-only data */
        . = ALIGN(4);
    } >BOOTLOADER
    
    /* ============ APPLICATION REGION ============ */
    
    /* The application vector table at the start of application flash */
    .isr_vector :
    {
        . = ALIGN(4);
        KEEP(*(.isr_vector))          /* Startup code */
        . = ALIGN(4);
    } >APP_FLASH
    
    /* The program code and other data goes into FLASH */
    .text :
    {
        . = ALIGN(4);
        *(.text)                      /* .text sections (code) */
        *(.text*)                     /* .text* sections (code) */
        *(.glue_7)                    /* glue arm to thumb code */
        *(.glue_7t)                   /* glue thumb to arm code */
        *(.eh_frame)
        
        KEEP (*(.init))
        KEEP (*(.fini))
        
        . = ALIGN(4);
        _etext = .;                   /* Define a global symbol at end of code */
    } >APP_FLASH
    
    /* Constant data goes into FLASH */
    .rodata :
    {
        . = ALIGN(4);
        *(.rodata)                    /* .rodata sections (constants, strings, etc.) */
        *(.rodata*)                   /* .rodata* sections (constants, strings, etc.) */
        . = ALIGN(4);
    } >APP_FLASH
    
    /* ARM Exception handling */
    .ARM.extab :
    {
        *(.ARM.extab* .gnu.linkonce.armextab.*)
    } >APP_FLASH
    
    .ARM :
    {
        __exidx_start = .;
        *(.ARM.exidx*)
        __exidx_end = .;
    } >APP_FLASH
    
    /* Used by the startup to initialize data */
    _sidata = LOADADDR(.data);
    
    /* Initialized data sections goes into RAM, load LMA copy after code */
    .data :
    {
        . = ALIGN(4);
        _sdata = .;                   /* Create a global symbol at data start */
        *(.data)                      /* .data sections */
        *(.data*)                     /* .data* sections */
        
        . = ALIGN(4);
        _edata = .;                   /* Define a global symbol at data end */
    } >RAM AT> APP_FLASH
    
    /* Uninitialized data section */
    . = ALIGN(4);
    .bss :
    {
        _sbss = .;                    /* Define a global symbol at bss start */
        *(.bss)
        *(.bss*)
        *(COMMON)
        
        . = ALIGN(4);
        _ebss = .;                    /* Define a global symbol at bss end */
    } >RAM
    
    /* User_heap_stack section, used to check that there is enough RAM left */
    ._user_heap_stack :
    {
        . = ALIGN(8);
        PROVIDE ( end = . );
        PROVIDE ( _end = . );
        . = . + _Min_Heap_Size;
        . = . + _Min_Stack_Size;
        . = ALIGN(8);
    } >RAM
    
    /* Remove information from the standard libraries */
    /DISCARD/ :
    {
        libc.a ( * )
        libm.a ( * )
        libgcc.a ( * )
    }
    
    .ARM.attributes 0 : { *(.ARM.attributes) }
}

/* Symbol definitions for startup code */
/* Start address for the initialization values of the .data section */
_sidata = LOADADDR(.data);

/* Global symbols for memory regions */
_flash_start = ORIGIN(APP_FLASH);
_flash_end = ORIGIN(APP_FLASH) + LENGTH(APP_FLASH);
_ram_start = ORIGIN(RAM);
_ram_end = ORIGIN(RAM) + LENGTH(RAM);
_heap_start = _end;
_heap_end = _ram_end;
_stack_start = _estack - _Min_Stack_Size;
_stack_end = _estack;

/* Bootloader symbols */
_bootloader_start = ORIGIN(BOOTLOADER);
_bootloader_end = ORIGIN(BOOTLOADER) + LENGTH(BOOTLOADER);
_bootloader_size = LENGTH(BOOTLOADER);

/* Application symbols */
_app_start = ORIGIN(APP_FLASH);
_app_end = ORIGIN(APP_FLASH) + LENGTH(APP_FLASH);
_app_size = LENGTH(APP_FLASH);

/* Debug symbols */
PROVIDE(HardFault_Handler = Default_Handler);
PROVIDE(MemManage_Handler = Default_Handler);
PROVIDE(BusFault_Handler = Default_Handler);
PROVIDE(UsageFault_Handler = Default_Handler);
PROVIDE(SVC_Handler = Default_Handler);
PROVIDE(DebugMon_Handler = Default_Handler);
PROVIDE(PendSV_Handler = Default_Handler);
PROVIDE(SysTick_Handler = Default_Handler);