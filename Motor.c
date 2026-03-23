#include "Motor.h"
#include "ti_msp_dl_config.h"

void Motor_Init(void) {
    // 基础硬件初始化已在 SYSCFG_DL_init() 完成
    // 初始状态让电机停止：清除 PA12, PA13 (A电机) 和 PB0, PB16 (B电机)
    DL_GPIO_clearPins(GPIOA, DL_GPIO_PIN_12 | DL_GPIO_PIN_13);
    DL_GPIO_clearPins(GPIOB, DL_GPIO_PIN_0 | DL_GPIO_PIN_16);
}

/**
 * @brief 控制双电机转速和方向
 */
void motor(int left_pwm, int right_pwm) {
    static int current_left_pwm = 0;
    static int current_right_pwm = 0;
    
    // ---------------- 左电机控制 (A电机: PA13, PA12) ----------------
    if (left_pwm > 0) {
        DL_GPIO_setPins(GPIOA, DL_GPIO_PIN_13);
        DL_GPIO_clearPins(GPIOA, DL_GPIO_PIN_12);
        current_left_pwm = left_pwm;
    } else if (left_pwm < 0) {
        DL_GPIO_clearPins(GPIOA, DL_GPIO_PIN_13);
        DL_GPIO_setPins(GPIOA, DL_GPIO_PIN_12);
        current_left_pwm = -left_pwm;
    } else {
        DL_GPIO_clearPins(GPIOA, DL_GPIO_PIN_12 | DL_GPIO_PIN_13);
        current_left_pwm = 0;
    }

    // ---------------- 右电机控制 (B电机: PB0, PB16) ----------------
    if (right_pwm > 0) {
        DL_GPIO_setPins(GPIOB, DL_GPIO_PIN_0);
        DL_GPIO_clearPins(GPIOB, DL_GPIO_PIN_16);
        current_right_pwm = right_pwm;
    } else if (right_pwm < 0) {
        DL_GPIO_clearPins(GPIOB, DL_GPIO_PIN_0);
        DL_GPIO_setPins(GPIOB, DL_GPIO_PIN_16);
        current_right_pwm = -right_pwm;
    } else {
        DL_GPIO_clearPins(GPIOB, DL_GPIO_PIN_0 | DL_GPIO_PIN_16);
        current_right_pwm = 0;
    }

    // --- 【关键修复】直接调用底层函数设置 PWM 占空比 ---
    // 假设你在 SysConfig 里把 PWM 模块命名为了 PWM_0（和官方例程一致）
    DL_Timer_setCaptureCompareValue(PWM_0_INST, current_left_pwm, GPIO_PWM_0_C0_IDX);
    DL_Timer_setCaptureCompareValue(PWM_0_INST, current_right_pwm, GPIO_PWM_0_C1_IDX);
}