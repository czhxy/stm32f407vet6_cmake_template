/* ==================================================
 * 1. 指定程序入口
 * ================================================== */
ENTRY(Reset_Handler) /* 指定程序入口为Reset_Handler函数 */  


/* ==================================================
 * 2. 定义存储器区域
 * ================================================== */
MEMORY
{
    FLASH(rx) : ORIGIN = 0x08000000, LENGTH = 512K
    RAM(rwx) : ORIGIN = 0x20000000, LENGTH = 128K
}   

/* ==================================================
 * 3. 定义栈顶和最小栈空间
 * ================================================== */
_estack = ORIGIN(RAM) + LENGTH(RAM);
_Min_Stack_Size = 0x800; /* 2KB */

/* ==================================================
 * 4. 定义输出段
 * ================================================== */
SECTIONS
{
    /* 4.1 中断向量表 */
    .isr_vector :
    {
        .  = ALIGN(4);
        KEEP(*(.isr_vector)) /* 因为后面C程序不一定会用到这个段，加上KEEP防止被优化删掉 */
        .  = ALIGN(4);
    }> FLASH

    /* 4.2 程序代码段 */
    .text :
    {
        .  = ALIGN(4);
        *(.text*) /* 包含所有代码段 */
        .  = ALIGN(4);
    }> FLASH

    /* 4.3 只读数据段 */
    .rodata :
    {
        . = ALIGN(4);
        *(.rodata*) /* 包含所有只读数据段 */
        . = ALIGN(4);
    }> FLASH

    /* 4.4 ARM 栈展开相关段 */
    .ARM.extab :
    {
        . = ALIGN(4);
        *(.ARM.extab*)
        . = ALIGN(4);
    }> FLASH

    .ARM.exidx :
    {
        . = ALIGN(4);
        *(.ARM.exidx*)
        . = ALIGN(4);
    }> FLASH

    /* 4.5 已初始化数据段 */
    .data :
    {
        . = ALIGN(4);
        _sdata = .;
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    }> RAM AT > FLASH

    _sidata = LOADADDR(.data);/* 定义.data段在flash中的加载地址 */

    /* 4.6 零初始化数据段 */
    .bss(NOLOAD) :
    {
        . = ALIGN(4);
        _sbss = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
    }> RAM

    /* 4.7 链接时检查 */
    ASSERT(ADDR(.isr_vector) == ORIGIN(FLASH), "isr_vector address error") /* 后续bootloader中注意更改 */ 
    ASSERT(_ebss+_Min_Stack_Size <= _estack, "Insufficient stack") 
}
