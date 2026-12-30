/** 
 * @file mod_led.c
 * @brief 通用功能模块，进行LED模块的具体实现， 
 *
 * 处理LED工作模式管理，LED 逻辑状态维护，
 * 非阻塞时间判断，状态转换处理，通过注入接口执行实际操作。
 * @note 不保存具体硬件映射。
**/

#include "mod_led.h"
#include <stdbool.h>
#include <stddef.h>

/** 
 * @brief 私有输出函数
 * @param led:LED 控制实例指针。
 * @param is_on:期望的逻辑输出状态
 * @pre 实例已绑定有效的 IO 操作接口。
**/
static void mod_led_write(mod_led_t *led,bool is_on)
{
    if(is_on)
    {
        led->io->on();
    }
    else
    {
        led->io->off();
    }
    led->is_on = is_on;
}

static mod_led_status_t mod_led_check(const mod_led_t *led)
{   
    if(led == NULL)
    {
        return MOD_LED_ERR_PARAM;
    }
    if(led->initialized == false)
    {
        return MOD_LED_ERR_INIT;
    }
    return MOD_LED_OK;
}

mod_led_status_t mod_led_init(mod_led_t *led, const mod_led_io_t *io,uint32_t interval_ms) 
{
    if ((led == NULL) || (io == NULL) || (interval_ms == 0U) || io->on == NULL || io->off == NULL) 
    {
        return MOD_LED_ERR_PARAM;
    }
    led->mode = MOD_LED_MODE_OFF;
    led->interval_ms = interval_ms;
    led->io = io;
    led->initialized = true;
    led->is_on = false;
    led->last_toggle_ms = 0U;
    led->time_valid = false;
    mod_led_write(led, false);
    return MOD_LED_OK;
}

mod_led_status_t mod_led_set_mode(mod_led_t *led, mod_led_mode_t mode) 
{   
    mod_led_status_t status = mod_led_check(led);
    if (status != MOD_LED_OK) {
        return status;
    }

    if (mode >= MOD_LED_MODE_END) {
        return MOD_LED_ERR_PARAM;
    }

    // 模式相同时直接返回
    if (led->mode == mode) {
        return MOD_LED_OK;
    }

    switch(mode)
    {
        case MOD_LED_MODE_OFF:
            led->time_valid = false;
            mod_led_write(led,false);
            break;

        case MOD_LED_MODE_ON:
            led->time_valid = false;
            mod_led_write(led,true);
            break;

        case MOD_LED_MODE_BLINK:
            led->time_valid = false;
            mod_led_write(led,true);
            break;

        default:
            return MOD_LED_ERR_PARAM;
    }
    led->mode = mode;
    return MOD_LED_OK;
    }

mod_led_status_t mod_led_set_interval(mod_led_t *led,uint32_t interval_ms)
{   
    mod_led_status_t status = mod_led_check(led);
    if(status != MOD_LED_OK)
    {
        return status;
    }
    if(interval_ms == 0U)
    {
        return MOD_LED_ERR_PARAM;
    }

    led->interval_ms = interval_ms;
    return MOD_LED_OK;
}

mod_led_status_t mod_led_get_mode(const mod_led_t *led,mod_led_mode_t *out_mode)
{   
    if(out_mode == NULL)
    {
        return MOD_LED_ERR_PARAM;
    }
    mod_led_status_t status = mod_led_check(led);
    if(status != MOD_LED_OK)
    {
        return status;
    }
    
    *out_mode = led->mode;
    return MOD_LED_OK;
}

mod_led_status_t mod_led_process(mod_led_t *led,uint32_t now_ms)
{
    mod_led_status_t status = mod_led_check(led);
    if(status != MOD_LED_OK)
    {
        return status;
    }
    if(led->mode != MOD_LED_MODE_BLINK)
    {
        return MOD_LED_OK;
    }

    if(!led->time_valid)
    {
        led->time_valid = true;
        led->last_toggle_ms = now_ms;
        return MOD_LED_OK;
    }
    //处理时间回绕，不用now_ms >= led->last_toggle_ms + led->interval_ms
    uint32_t elapsed_ms = now_ms - led->last_toggle_ms;
    if(elapsed_ms >= led->interval_ms)
    {
        mod_led_write(led,!led->is_on);
        led->last_toggle_ms = now_ms;
    }
    return MOD_LED_OK;
}