/** 
 * @file bsp_led.c
 * @brief 板载LED私有实现
 * @note 注意函数实现中不要直接出现GPIOC等具体硬件，要使用硬件抽象
**/

#include "bsp_led.h"
#include "board_config.h"
#include "stm32f4xx.h"


// 1. 当前实现使用 STM32 SPL。
// 2. 实际硬件映射来自板级配置。
// 3. 如何处理有效电平:设置active_level，操作都基于active_level，active_level与bsp实际硬件绑定
// 4. 如何默认保持 LED 熄灭:输出无效电平
// 5. 模块需要依赖哪些底层服务:依赖hal和config_board硬件配置

// 必要配置检查
#ifndef BOARD_LED_PORT
#error "led端口配置错误"
#endif

#ifndef BOARD_LED_PIN
#error "led引脚配置错误"
#endif

#ifndef BOARD_LED_ACTIVE_LEVEL
#error "led有效电平配置错误"
#endif

// 私有映射
#if BOARD_LED_PORT == BOARD_PORT_A

    #define LED_GPIO_PORT    GPIOA
    #define LED_GPIO_CLK     RCC_AHB1Periph_GPIOA

#elif BOARD_LED_PORT == BOARD_PORT_B

    #define LED_GPIO_PORT    GPIOB
    #define LED_GPIO_CLK     RCC_AHB1Periph_GPIOB

#elif BOARD_LED_PORT == BOARD_PORT_C

    #define LED_GPIO_PORT    GPIOC
    #define LED_GPIO_CLK     RCC_AHB1Periph_GPIOC


#else

    #error "不支持的LED端口配置"

#endif

#define LED_GPIO_PIN (1U<<(BOARD_LED_PIN))

#if BOARD_LED_ACTIVE_LEVEL == BOARD_LEVEL_LOW

    #define LED_ACTIVE_LEVEL Bit_RESET
    #define LED_INACTIVE_LEVEL Bit_SET

#elif BOARD_LED_ACTIVE_LEVEL == BOARD_LEVEL_HIGH

    #define LED_ACTIVE_LEVEL Bit_SET
    #define LED_INACTIVE_LEVEL Bit_RESET
#else

    #error "LED有效电平配置错误"

#endif

//私有函数实现
static void led_set_level(BitAction level)
{
    GPIO_WriteBit(LED_GPIO_PORT,LED_GPIO_PIN,level);
}

//公开函数实现
void bsp_led_init(void)
{
    RCC_AHB1PeriphClockCmd(LED_GPIO_CLK,ENABLE);
    GPIO_InitTypeDef GPIO_InitStructure;
    led_set_level(LED_INACTIVE_LEVEL);
    GPIO_StructInit(&GPIO_InitStructure);
    GPIO_InitStructure.GPIO_Pin = LED_GPIO_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_InitStructure.GPIO_Speed = GPIO_Medium_Speed;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_Init(LED_GPIO_PORT, &GPIO_InitStructure);
}

void bsp_led_on(void)
{
    led_set_level(LED_ACTIVE_LEVEL);
}

void bsp_led_off(void)
{
    led_set_level(LED_INACTIVE_LEVEL);
}

void bsp_led_toggle(void)
{
    uint8_t current_level = GPIO_ReadOutputDataBit(LED_GPIO_PORT,LED_GPIO_PIN);
    led_set_level(current_level == (uint8_t)Bit_SET ? Bit_RESET : Bit_SET);
}
