#ifndef BOARDPINS_H
#define BOARDPINS_H

/**
 * 树莓派 4B — gpiochip0 的 line offset 与 BCM 编号一致（gpioinfo 中 GPIO0–GPIO27）
 *
 * | 功能           | BCM | line | 物理引脚 | 说明              |
 * |----------------|-----|------|----------|-------------------|
 * | DHT11 数据     |  4  |  4   | Pin 7    | 单总线温湿度      |
 * | 继电器         | 17  | 17   | Pin 11   | 数字输出          |
 * | 灯/输出        | 27  | 27   | Pin 13   | 数字输出          |
 * | 光敏(数字模块) | 22  | 22   | Pin 15   | 数字输入，无板载ADC |
 * | 舵机 PWM0      | 18  | 18   | Pin 12   | sysfs pwmchip0 ch0 |
 *
 * gpiochip1 为电源/LED 等，勿用于外设。
 */
namespace BoardPins {

inline constexpr const char *GPIO_CHIP = "/dev/gpiochip0";

inline constexpr unsigned int DHT11_LINE = 4;
inline constexpr unsigned int RELAY_LINE = 17;
inline constexpr unsigned int LIGHT_LINE = 27;
inline constexpr unsigned int LIGHT_SENSOR_LINE = 22;

/** 兼容旧配置字段名，树莓派用 GPIO 光敏线而非 ADC 通道 */
inline constexpr int LIGHT_ADC_CHANNEL = static_cast<int>(LIGHT_SENSOR_LINE);

inline constexpr const char *PWM_CHIP_NAME = "pwmchip0";
inline constexpr unsigned int SERVO_PWM_CHANNEL = 0;  // GPIO18 / PWM0

inline constexpr unsigned int PWM_PERIOD_NS = 20000000;   // 50Hz
inline constexpr unsigned int PWM_DUTY_CLOSED_NS = 500000;
inline constexpr unsigned int PWM_DUTY_OPEN_NS = 2500000;

} // namespace BoardPins

#endif
