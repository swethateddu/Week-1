#include <stdint.h>

#define RCC_APB2ENR   (*(volatile uint32_t *)(0x40021000 + 0x18))
#define GPIOC_CRH     (*(volatile uint32_t *)(0x40011000 + 0x04))
#define GPIOC_ODR     (*(volatile uint32_t *)(0x40011000 + 0x0C))

#define SYST_CSR (*(volatile uint32_t *)(0xE000E010))
#define SYST_RVR (*(volatile uint32_t *)(0xE000E014))
#define SYST_CVR (*(volatile uint32_t *)(0xE000E018))

#define GPIOA_CRL     (*(volatile uint32_t *)(0x40010800 + 0x00))
#define GPIOA_ODR     (*(volatile uint32_t *)(0x40010800 + 0x0C))
#define GPIOA_IDR     (*(volatile uint32_t *)(0x40010800 + 0x08))

void delay_ms(uint32_t ms) {
    // Set reload value for 1ms (8000 ticks at 8MHz)
    SYST_RVR = 7000 - 1;
    SYST_CVR = 0;             // Clear current value
    SYST_CSR = 0x5;           // Enable SysTick, use processor clock (CLKSOURCE=1, ENABLE=1)

    for (uint32_t i = 0; i < ms; i++) {
        // Wait until COUNTFLAG (bit 16) is set
        while ((SYST_CSR & (1 << 16)) == 0);
    }
    
    SYST_CSR = 0; // Disable SysTick after delay
}

int main(void) {
    // 1. Enable GPIOC and GPIOA clocks
    RCC_APB2ENR |= (1 << 4) | (1 << 2);

    // 2. Configure PC13 as output (LED)
    GPIOC_CRH &= ~(0xF << 20); 
    GPIOC_CRH |=  (0x3 << 20); 
      
    // 3. Configure PA0 as input with pull-up (Button)
    GPIOA_CRL &= ~(0xF << 0);
    GPIOA_CRL |=  (0x8 << 0); 
    GPIOA_ODR |=  (1 << 0);
    

    while (1) {
        // Check if button is pressed (PA0 goes LOW)
        if (!(GPIOA_IDR & (1 << 0))) {
            // Fast blink when pressed
            GPIOC_ODR ^= (1 << 13);
            delay_ms(100);
        } else {
            // Slow blink when released
            GPIOC_ODR ^= (1 << 13);
            delay_ms(500);
        }
    }
}
