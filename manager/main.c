/**
 * @file main.c
 * @brief 系统装配与程序入口
 *
 * 根据功能配置组织设备初始化。
 * 不直接操作底层硬件。
 */
#if FEAT_LED
    #include "bsp_led.h"
#endif
static void manager_init(void)
{
    #if FEAT_LED
        bsp_led_init();
    #endif
}
int main(void)
{   
    manager_init();
    /* 当前 LED 点亮属于临时集成测试 */
    #if FEAT_LED
        bsp_led_on();
    #endif
    
    while (1)
    {
        /* code */
    }
}