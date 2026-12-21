/*
 * 01-gpio-led/main.c
 *
 * 目标：用 STM32 标准外设库（SPL）让 PC13 板载 LED 每 500ms 翻转一次。
 * 硬件：STM32F103C8T6（Blue Pill），LED 接 PC13，低电平点亮。
 * 说明：这不是完整工程，把本文件放进一个能编译的 SPL 工程中。
 */

#include "stm32f10x.h"
#include "stm32f10x_gpio.h"
#include "stm32f10x_rcc.h"

/*
 * 用 SysTick 轮询实现毫秒延时。
 * SysTick 是 24 位递减计数器，这里使用 HCLK 作为时钟源。
 * 重装值 = HCLK / 1000 - 1，即每 1ms 重装一次。
 */
static void delay_ms(uint32_t ms)
{
    SysTick->CTRL = 0U;                              /* 先关闭 SysTick，改 LOAD 更安全 */
    SysTick->LOAD = SystemCoreClock / 1000U - 1U;    /* 例：72MHz 时为 71999 */
    SysTick->VAL = 0U;                               /* 清除当前计数值 */
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk |
                    SysTick_CTRL_ENABLE_Msk;         /* HCLK 作为时钟源，启动计数 */

    while (ms-- > 0U) {
        /* COUNTFLAG 在计数器从 1 变为 0 时置 1，读取 CTRL 后自动清零 */
        while ((SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk) == 0U) {
        }
    }

    SysTick->CTRL = 0U;                              /* 用完关闭，少占 SysTick */
}

static void led_init(void)
{
    GPIO_InitTypeDef gpio;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);

    gpio.GPIO_Pin = GPIO_Pin_13;
    gpio.GPIO_Speed = GPIO_Speed_2MHz;
    gpio.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_Init(GPIOC, &gpio);

    GPIO_SetBits(GPIOC, GPIO_Pin_13);                /* 先熄灭 LED（低电平点亮） */
}

int main(void)
{
    led_init();

    for (;;) {
        GPIO_ResetBits(GPIOC, GPIO_Pin_13);          /* PC13=0，LED 亮 */
        delay_ms(500U);

        GPIO_SetBits(GPIOC, GPIO_Pin_13);            /* PC13=1，LED 灭 */
        delay_ms(500U);
    }
}
