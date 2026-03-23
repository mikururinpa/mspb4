#include "ti_msp_dl_config.h"
#include "Delay.h"
#include "Motor.h"
#include "PWM.h"
#include "sensor.h"
#include "Encoder.h"
#include "Key.h"           
#include "menu.h"            
#include "oled_hardware_i2c.h" 
#include "line.h"     

// 声明外部变量
extern volatile int16_t encoder_r_count; 
extern volatile int16_t encoder_l_count;
extern int Map_Selection;                
extern int Loop_Target;                   

volatile uint32_t time = 0; 
void SysTick_Handler(void) {
    time++;  
}

int main(void) {
    // 1. 初始化底层硬件
    SYSCFG_DL_init();
    
    // 2. 开启绝对物理中断
    NVIC_EnableIRQ(GPIOA_INT_IRQn); 
    NVIC_EnableIRQ(GPIOB_INT_IRQn); 

    // 3. 开启系统滴答定时器
    DL_SYSTICK_enable();

    // 4. 初始化核心外设
    Delay_Init();
    Motor_Init();
    key_init();    
    
    Delay_ms(500); 
    OLED_Init();   

    /* // --- [编码器自测环节已注释] ---
    OLED_Clear();
    
    while(KEY0 != 0) {
        OLED_ShowString(0, 0, (uint8_t*)"Encoder Check:", 16);
        
        // 显示左轮
        OLED_ShowString(0, 2, (uint8_t*)"L:", 16);
        if(encoder_l_count >= 0) {
            OLED_ShowString(20, 2, (uint8_t*)" ", 16);
            OLED_ShowNum(36, 2, encoder_l_count, 5, 16);
        } else {
            OLED_ShowString(20, 2, (uint8_t*)"-", 16);
            OLED_ShowNum(36, 2, -encoder_l_count, 5, 16);
        }
        
        // 显示右轮
        OLED_ShowString(0, 4, (uint8_t*)"R:", 16);
        if(encoder_r_count >= 0) {
            OLED_ShowString(20, 4, (uint8_t*)" ", 16);
            OLED_ShowNum(36, 4, encoder_r_count, 5, 16);
        } else {
            OLED_ShowString(20, 4, (uint8_t*)"-", 16);
            OLED_ShowNum(36, 4, -encoder_r_count, 5, 16);
        }
        
        OLED_ShowString(0, 6, (uint8_t*)"Press K0 Skip", 12);
        Delay_ms(100);
    }
    */

    // --- [主程序发车跑图逻辑] ---
    while(1) {
        Menu_Init();
        Menu_Run(); 
        
        OLED_Clear();
        Delay_ms(50); 
        OLED_ShowString(0, 2, (uint8_t*)"  Ready...  ", 16); 
        Delay_ms(1000); 
        
        OLED_Clear();
        Delay_ms(50);
        OLED_ShowString(0, 2, (uint8_t*)"    GO!     ", 16); 
        
        PID_Reset();

        if (Map_Selection == 1) {
            Run_Normal_Map(Loop_Target);
        } else {
            Run_Square_Map(Loop_Target);
        }
        
        motor(0, 0);
        
        OLED_Clear();
        Delay_ms(50);
        OLED_ShowString(0, 2, (uint8_t*)"  Finished! ", 16);
        Delay_ms(2000); 
    }
}