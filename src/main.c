#include <stdint.h>

#define RCC_BASE        0x40021000U
#define GPIOA_BASE      0x48000000U

#define RCC_AHBENR      (*(volatile uint32_t *)(RCC_BASE  + 0x14U))
#define GPIOA_MODER     (*(volatile uint32_t *)(GPIOA_BASE + 0x00U))
#define GPIOA_ODR       (*(volatile uint32_t *)(GPIOA_BASE + 0x14U))

#define IOPAEN          (1U << 17)
#define LED_PIN         1U

// HAL

#define PIN_ON(x)   GPIOA_ODR |= (1 << (x));
#define PIN_OFF(x)  GPIOA_ODR &= ~(1 << (x));

int main(void)
{
    RCC_AHBENR |= IOPAEN;

    GPIOA_MODER &= ~(3U << (LED_PIN * 2));
    GPIOA_MODER |=  (1U << (LED_PIN * 2));

    GPIOA_ODR |= (1U << LED_PIN);

    while (1)
    {
        PIN_ON(LED_PIN);
        for (int i = 0; i < 100000; i++) {};
        PIN_OFF(LED_PIN);
        for (int i = 0; i < 100000; i++) {};
    }
}
