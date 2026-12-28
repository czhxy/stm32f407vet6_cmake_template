#ifndef BSP_LED_H
#define BSP_LED_H

/** 
 * @file bsp_led.h
 * @brief 板载LED公开操作接口
 *
 * 提供板载LED的基础控制能力
 * 模块内部处理硬件映射及有效电平差异
 *
 *
 * @note 本模块不依赖操作系统，不处理闪烁频率，闪灯状态机等内容
**/

/** 
 * @brief 初始化板载 LED。
 *
 * @pre 系统基础初始化已经完成。
 * @post LED 处于熄灭状态。
 *
 * @note 允许重复初始化，每次初始化均恢复默认熄灭状态。
 */
void bsp_led_init(void);

/**
 * @brief 点亮板载 LED。
 *
 * @pre 板载LED初始化已完成。
 * @post LED 处于点亮状态。
 *
 * @note 允许重复点亮。
 */
void bsp_led_on(void);

/**
 * @brief 熄灭板载 LED。
 *
 * @pre 板载LED初始化已完成。
 * @post LED 处于熄灭状态。
 *
 * @note 允许重复熄灭。
 */
void bsp_led_off(void);

/**
 * @brief 翻转板载 LED。
 *
 * @pre 板载LED初始化已完成
 * @post LED 状态翻转
 *
 */
void bsp_led_toggle(void);

#endif
