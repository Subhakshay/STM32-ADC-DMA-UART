#include <stdint.h>

// --- Register Definitions ---
#define PERIPH_BASE        (0x40000000UL)
#define AHB1PERIPH_BASE    (PERIPH_BASE + 0x00020000UL)
#define APB2PERIPH_BASE    (PERIPH_BASE + 0x00010000UL)
#define RCC_BASE           (AHB1PERIPH_BASE + 0x3800UL)
#define GPIOA_BASE         (AHB1PERIPH_BASE + 0x0000UL)
#define USART1_BASE        (APB2PERIPH_BASE + 0x1000UL)

#define RCC_AHB1ENR        (*(volatile uint32_t *)(RCC_BASE + 0x30))
#define RCC_APB2ENR        (*(volatile uint32_t *)(RCC_BASE + 0x44))
#define GPIOA_MODER        (*(volatile uint32_t *)(GPIOA_BASE + 0x00))
#define GPIOA_AFRL         (*(volatile uint32_t *)(GPIOA_BASE + 0x20))
#define USART1_SR          (*(volatile uint32_t *)(USART1_BASE + 0x00))
#define USART1_DR          (*(volatile uint32_t *)(USART1_BASE + 0x04))
#define USART1_BRR         (*(volatile uint32_t *)(USART1_BASE + 0x08))
#define USART1_CR1         (*(volatile uint32_t *)(USART1_BASE + 0x0C))

void SystemInit(void) {}

void USART1_SendChar(char c) {
    while (!((USART1_SR) & (1 << 7)));
    USART1_DR = c;
}

void USART1_SendString(char* str) {
    while (*str) USART1_SendChar(*str++);
}

void NumToString(uint16_t num, char* buffer) {
    int i = 0;
    if (num == 0) { buffer[0] = '0'; buffer[1] = 0; return; }
    char temp[6];
    while (num > 0) { temp[i++] = (num % 10) + '0'; num /= 10; }
    int j = 0;
    for (i--; i >= 0; i--) buffer[j++] = temp[i];
    buffer[j] = 0;
}

// Global variable for Renode interaction
volatile uint16_t simulated_adc_val = 0;

int main(void) {
    // 1. Enable Clocks
    RCC_AHB1ENR |= (1 << 0);
    RCC_APB2ENR |= (1 << 4);

    // 2. GPIO Setup
    GPIOA_MODER |= (2 << 18);
    GPIOA_AFRL |= (7 << 4);

    // 3. UART Setup
    USART1_BRR = 0x8B;
    USART1_CR1 |= (1 << 3) | (1 << 13);

    char msg[32];
    USART1_SendString("\r\n--- STM32 Ready ---\r\n");

    // Initialize "last_val" to something impossible (like 0xFFFF) 
    // so it prints the 0 at least once at startup.
    uint16_t last_val = 0xFFFF;

    while (1) {
        uint16_t current_val = simulated_adc_val;

        // ONLY print if the value has changed!
        if (current_val != last_val) {
            USART1_SendString("ADC Value: ");
            NumToString(current_val, msg);
            USART1_SendString(msg);
            USART1_SendString("\r\n");

            // Update the memory so we don't print again
            last_val = current_val;
        }

        // Small delay to save CPU power
        for (volatile int i = 0; i < 1000; i++);
    }
}