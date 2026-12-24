#include "stm32f4xx.h"
#include "main.h"
#include "registers.h"

extern uint32_t SystemCoreClock;

void initGPIO(void)
{
    uint32_t clockStatus;

    /* Включаем тактирование портов D, E и F */
    RCC_AHB1ENR |= GPIO_CLOCK_ENABLE_MASK;
    clockStatus = RCC_AHB1ENR;
    (void)clockStatus;

    /* Сбрасываем состояние светодиодов */
    *(volatile uint32_t*)0x40020C18UL = 0x3800UL << 16; /* GPIOD_BSRR */
    GPIOE_BSRR = LED_PORT_E_MASK << 16;

    /* PD13, PD12 и PD11: прямое обращение к памяти по абсолютным адресам регистров GPIO D */
    *(volatile uint32_t*)0x40020C00UL =
        (*(volatile uint32_t*)0x40020C00UL & ~0x0FC00000UL) | 0x05400000UL; /* MODER: выход */
    *(volatile uint32_t*)0x40020C04UL &= ~0x3800UL;       /* OTYPER: push-pull */
    *(volatile uint32_t*)0x40020C08UL &= ~0x0FC00000UL; /* OSPEEDR: низкая скорость */
    *(volatile uint32_t*)0x40020C0CUL &= ~0x0FC00000UL; /* PUPDR: без подтяжки */

    /* PE3-PE5: настройка выходов через собственные директивы и макросы */
    GPIOE_MODER = (GPIOE_MODER & ~GPIOE_LED_FIELDS_MASK) | GPIOE_LED_OUTPUT_MODE;
    GPIOE_OTYPER &= ~LED_PORT_E_MASK;
    GPIOE_OSPEEDR &= ~GPIOE_LED_FIELDS_MASK;
    GPIOE_PUPDR &= ~GPIOE_LED_FIELDS_MASK;

    /* Настраиваем PF8 и PF7 как входы с подтяжкой к питанию */
    MODIFY_REG(GPIOF->MODER, GPIOF_BUTTON_FIELDS_MASK, 0UL);
    MODIFY_REG(GPIOF->PUPDR, GPIOF_BUTTON_FIELDS_MASK, GPIOF_BUTTON_PULLUP);
}

void initSysTick(void)
{
    SYST_RVR = (SystemCoreClock / SYSTICK_TICK_RATE_HZ) - 1UL;
    SYST_CVR = 0UL;
    SYST_CSR = SYSTICK_CONTROL_VALUE;
}

void delay1ms(void)
{
    while ((SYST_CSR & SYSTICK_COUNTFLAG_MASK) == 0UL)
    {
    }
}
