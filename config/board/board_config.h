#ifndef BOARD_CONFIG_H
#define BOARD_CONFIG_H

/* ==================================================
 * 1. 板级端口标识
 * ================================================== */
#define BOARD_PORT_A 0U
#define BOARD_PORT_B 1U
#define BOARD_PORT_C 2U

/* ==================================================
 * 2. 板级逻辑电平标识
 * ================================================== */
#define BOARD_LEVEL_LOW 0U
#define BOARD_LEVEL_HIGH 1U

/* ==================================================
 * 3. LED硬件配置
 * ================================================== */
#define BOARD_LED_PORT BOARD_PORT_C
#define BOARD_LED_PIN 0U
#define BOARD_LED_ACTIVE_LEVEL BOARD_LEVEL_LOW

/* ==================================================
 * 4. 配置合法性检查
 * ================================================== */
#if (BOARD_LED_PIN > 15) || (BOARD_LED_PIN < 0)
#error "引脚配置错误"
#endif


#endif
