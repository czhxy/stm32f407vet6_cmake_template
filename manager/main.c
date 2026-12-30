/**
 * @file main.c
 * @brief 系统装配与程序入口
 *
 * 根据功能配置组织设备初始化。
 * 不直接操作底层硬件。
 */


#include <stdbool.h>

#if FEAT_LED

#include "bsp_led.h"

/* 引入软件模块头文件 */
#include "func_config.h"
/* 引入功能配置头文件 */
#include "mod_led.h"

/* 定义长期有效的 LED 实例 */
static mod_led_t status_led;

/* 定义长期有效的只读 IO 接口表 */

static const mod_led_io_t status_led_io = {
    .on  = bsp_led_on,
    .off = bsp_led_off
};

#endif
#if FEAT_LED

static bool manager_led_init(void)
{
    /* 1. 初始化 BSP */
    bsp_led_init();
    /* 2. 初始化 Middleware 并注入 IO */
    mod_led_status_t status = mod_led_init(&status_led,&status_led_io,FUNC_LED_INTERVAL_MS);
    /* 3. 检查模块初始化结果 */
    if (status != MOD_LED_OK)
    {
        /* 初始化失败处理 */
        return false;
    }
    /* 4. 设置常亮模式 */
    status = mod_led_set_mode(&status_led, MOD_LED_MODE_ON);
    if (status != MOD_LED_OK)
    {
        /* 设置失败处理 */
        return false;
    }
    /* 5. 返回初始化结果 */
    return true;
}

#endif
static void manager_init(void)
{   
    #if FEAT_LED
        bool status = manager_led_init();
        if(!status)
        {
            /* 暂时不做异常处理 */
        }
    #endif
}
// static void manager_process(uint32_t now_ms)
// {
//     /* 推进需要时间信息的模块 */
//     #if FEAT_LED
//         mod_led_process(&status_led, now_ms);
//     #endif
// }
int main(void)
{   
    manager_init();
    
    while (1)
    {
        /* code */
    }
}