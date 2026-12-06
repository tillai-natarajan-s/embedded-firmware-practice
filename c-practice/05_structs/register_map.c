#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

// Padding example
typedef struct {
    uint8_t  a;
    uint32_t b;
    uint8_t  c;
} Padded;

typedef struct {
    uint32_t b;
    uint8_t  a;
    uint8_t  c;
} Reordered;

// Register map: same layout as the datasheet
typedef struct {
    volatile uint32_t MODER;    // offset 0
    volatile uint32_t OTYPER;   // offset 4
    volatile uint32_t OSPEEDR;  // offset 8
    volatile uint32_t PUPDR;    // offset 12
    volatile uint32_t IDR;      // offset 16
    volatile uint32_t ODR;      // offset 20
} GPIO_TypeDef;

// On a PC, use a normal struct instead of a real address
static GPIO_TypeDef fake_gpioa;

int main(void) {
    printf("sizeof Padded    = %zu\n", sizeof(Padded));       // 12
    printf("sizeof Reordered = %zu\n", sizeof(Reordered));    // 8
    printf("offset a=%zu b=%zu c=%zu\n",
           offsetof(Padded, a), offsetof(Padded, b), offsetof(Padded, c));  // 0 4 8
    printf("offset MODER=%zu ODR=%zu\n",
           offsetof(GPIO_TypeDef, MODER), offsetof(GPIO_TypeDef, ODR));    // 0 20

    GPIO_TypeDef *GPIOA = &fake_gpioa;

    GPIOA->MODER = 0;
    GPIOA->MODER |= (1U << 10);     // pin 5 mode: bit 10 = 1 (output)
    GPIOA->ODR = 0x20;              // bit 5 = 1 (pin 5 high)

    printf("MODER=%u ODR=%u\n", GPIOA->MODER, GPIOA->ODR);   // 1024 32
    return 0;
}