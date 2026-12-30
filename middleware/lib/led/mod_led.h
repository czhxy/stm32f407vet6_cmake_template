/**
 * @file mod_led.h
 * @brief 提供通用LED控制能力，包括点亮熄灭，闪烁时间
 *
 * 通过外部注入接口控制 LED。
 * 外部提供时间基准。
 * 非阻塞运行。
 * 支持多个独立实例。
 *
 * @note 不保存具体的硬件依赖，不依赖操作系统，不负责解释产品的故障状态
 **/
#ifndef MOD_LED_H
#define MOD_LED_H
#include <stdint.h>
#include <stdbool.h>
typedef enum {
  MOD_LED_MODE_OFF = 0,
  MOD_LED_MODE_ON,
  MOD_LED_MODE_BLINK,
  MOD_LED_MODE_END,
} mod_led_mode_t;

typedef enum {
  MOD_LED_OK = 0,
  MOD_LED_ERR_PARAM,
  MOD_LED_ERR_INIT,
} mod_led_status_t;

typedef struct mod_led mod_led_t;
typedef struct mod_led_io mod_led_io_t;

typedef void (*mod_led_cb_t)(void);

/**
 * 
 * @brief LED 设备操作接口。
 * 
 * @note 操作函数由外部装配层提供。
 * 下面结构体定义的操作函数必须提供，并且具有以下特性： 
 * 同步执行
 * 非阻塞
 * 具有幂等性
 * 不负责设备的初始化
**/
struct mod_led_io {
  mod_led_cb_t on; /* 点亮设备。*/
  mod_led_cb_t off;/* 熄灭设备。*/
};

/** 
 * @brief LED 控制实例上下文。
 * 
 * @note
 * 每个结构体对象代表一个独立 LED 控制实例。
 * 实例由外部装配层持有。
 * 操作接口由外部提供。
 * 实例内部维护独立的逻辑状态和时间状态。
 * 调用者通过公开 API 操作实例。
 * IO 操作接口的生命周期应覆盖实例使用期间。
**/
struct mod_led {
  const mod_led_io_t *io;
  mod_led_mode_t mode; // LED工作模式
  bool is_on;          // LED当前开关状态
  bool initialized;    // LED是否已经初始化
  bool time_valid;     // 时间戳是否有效（看是否初始化）
  uint32_t interval_ms;
  uint32_t last_toggle_ms; // 当前闪烁计时基准，记录首次计时或上次翻转的时间戳。
};

/**
 * @brief 初始化LED模块
 *
 * @param led:LED 控制实例指针
 * @param io:外部注入的 LED 操作接口
 * @param interval_ms:默认的闪烁间隔
 * @return 返回模块操作状态
 *
 * @post LED初始化为熄灭状态
 *
 * @note IO 指针不能为空。必要函数指针不能为空。外部提前完成硬件初始化。
 *       接口对象在实例使用期间保持有效。参数非法时报告对应错误。
 **/
mod_led_status_t mod_led_init(mod_led_t *led,const mod_led_io_t *io,uint32_t interval_ms);

/**
 * @brief 设置LED模块的模式
 *
 * @param led:LED 控制实例指针
 * @param mode:LED设置的模式
 *
 * @return 返回模块操作状态
 *
 * @pre 实例已经成功初始化。
 * @post 设置成功后进入指定工作模式
 *
 * @note 重复设置相同模式不重置闪烁进度。
 **/
mod_led_status_t mod_led_set_mode(mod_led_t *led, mod_led_mode_t mode);

/**
 * @brief 设置LED模块的闪烁间隔
 *
 * @param led:LED 控制实例指针
 * @param interval_ms:相邻两次输出翻转之间的时间，单位为毫秒。
 *
 * @return 返回模块操作状态
 *
 * @pre 实例已经成功初始化。
 * @post LED闪烁间隔设置为对应的时间
 *
 * @note interval_ms 不允许为 0。参数错误时保持原间隔。修改间隔不自动改变工作模式。修改间隔时保留原计时基准。
 **/
mod_led_status_t mod_led_set_interval(mod_led_t *led, uint32_t interval_ms);

/**
 * @brief 根据外部提供的当前时间，推进 LED 模块的非阻塞状态处理。
 *
 * @param led:LED 控制实例指针
 * @param now_ms:外部提供的时间戳
 * @return 返回模块操作状态
 *
 * @pre 实例已经成功初始化。
 * @post 根据外部提供的时间执行对应的操作
 *
 * @note
 **/
mod_led_status_t mod_led_process(mod_led_t *led, uint32_t now_ms);

/**
 * @brief 获取LED模块的模式
 *
 * @param led:LED 控制实例指针
 * @param out_mode:获取当前led的模式
 * @return 返回模块操作状态
 *
 * @pre LED已初始化完成
 * @post 获取当前LED的模式
 *
 * @note
 **/
mod_led_status_t mod_led_get_mode(const mod_led_t *led,mod_led_mode_t *out_mode);

#endif
