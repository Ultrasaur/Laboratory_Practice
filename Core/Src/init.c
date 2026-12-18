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
    *(volatile uint32_t*)0x40020C18UL = 0x70UL << 16; /* GPIOD_BSRR */
    GPIOE_BSRR = LED_PORT_E_MASK << 16;

    /* PD4-PD6: прямое обращение к памяти по абсолютным адресам регистров GPIO D */
    *(volatile uint32_t*)0x40020C00UL =
        (*(volatile uint32_t*)0x40020C00UL & ~0x00003F00UL) | 0x00001500UL; /* MODER: выход */
    *(volatile uint32_t*)0x40020C04UL &= ~0x70UL;       /* OTYPER: push-pull */
    *(volatile uint32_t*)0x40020C08UL &= ~0x00003F00UL; /* OSPEEDR: низкая скорость */
    *(volatile uint32_t*)0x40020C0CUL &= ~0x00003F00UL; /* PUPDR: без подтяжки */

    /* PE3-PE5: настройка выходов через собственные директивы и макросы */
    GPIOE_MODER = (GPIOE_MODER & ~GPIOE_LED_FIELDS_MASK) | GPIOE_LED_OUTPUT_MODE;
    GPIOE_OTYPER &= ~LED_PORT_E_MASK;
    GPIOE_OSPEEDR &= ~GPIOE_LED_FIELDS_MASK;
    GPIOE_PUPDR &= ~GPIOE_LED_FIELDS_MASK;

    /* Настраиваем PF8 и PF7 как входы с подтяжкой к питанию */
    GPIOF_MODER &= ~GPIOF_BUTTON_FIELDS_MASK;
    GPIOF_PUPDR = (GPIOF_PUPDR & ~GPIOF_BUTTON_FIELDS_MASK) | GPIOF_BUTTON_PULLUP;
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
