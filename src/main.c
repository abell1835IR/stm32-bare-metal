#include <stdint.h>

#define RCC_BASE        0x40021000U
#define GPIOA_BASE      0x48000000U

#define RCC_APB1ENR     (*(volatile uint32_t *)(RCC_BASE + 0x1CU))
#define RCC_AHBENR      (*(volatile uint32_t *)(RCC_BASE  + 0x14U))
#define GPIOA_MODER     (*(volatile uint32_t *)(GPIOA_BASE + 0x00U))
#define GPIOA_ODR       (*(volatile uint32_t *)(GPIOA_BASE + 0x14U))

#define TIM14_BASE      0x40002000U
#define TIM14_CR1       (*(volatile uint32_t *)(TIM14_BASE + 0x00U))
#define TIM14_DIER      (*(volatile uint32_t *)(TIM14_BASE + 0x0CU))
#define TIM14_SR        (*(volatile uint32_t *)(TIM14_BASE + 0x10U))
#define TIM14_EGR       (*(volatile uint32_t *)(TIM14_BASE + 0x14U))
#define TIM14_PSC       (*(volatile uint32_t *)(TIM14_BASE + 0x28U))
#define TIM14_ARR       (*(volatile uint32_t *)(TIM14_BASE + 0x2CU))

#define NVIC_ISER       (*(volatile uint32_t *)0xE000E100U)

#define IOPAEN          (1U << 17)
#define TIM14EN         (1U << 8)
#define LED_PIN         1U

#define TIM_CR1_CEN     (1U << 0)
#define TIM_DIER_UIE    (1U << 0)
#define TIM_SR_UIF      (1U << 0)
#define TIM_EGR_UG      (1U << 0)

#define TIM14_IRQ_BIT   (1U << 19)

// HAL

#define PIN_ON(x)   GPIOA_ODR |= (1 << (x));
#define PIN_OFF(x)  GPIOA_ODR &= ~(1 << (x));

void TIM14_IRQHandler(void)
{
    if (TIM14_SR & TIM_SR_UIF)
    {
        TIM14_SR &= ~TIM_SR_UIF;
        GPIOA_ODR ^= (1U << LED_PIN);
    }
}


int main(void)
{
    RCC_AHBENR |= IOPAEN;

    GPIOA_MODER &= ~(3U << (LED_PIN * 2));
    GPIOA_MODER |=  (1U << (LED_PIN * 2));

    RCC_APB1ENR |= TIM14EN;

    TIM14_PSC = 7999;
    TIM14_ARR = 2999;

    TIM14_EGR = TIM_EGR_UG;
    TIM14_SR &= ~TIM_SR_UIF;

    TIM14_DIER |= TIM_DIER_UIE;
    NVIC_ISER |= TIM14_IRQ_BIT;

    TIM14_CR1 |= TIM_CR1_CEN;

    while (1)
    {
    
    }
}
