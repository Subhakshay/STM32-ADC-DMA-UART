#include <stdint.h>

extern uint32_t _estack;
extern void SystemInit(void);
extern int main(void);

void Reset_Handler(void) {
    SystemInit();
    main();
}

// Vector Table at 0x00000000
__attribute__((section(".isr_vector")))
void (* const g_pfnVectors[])(void) = {
    (void (*)(void))((uint32_t)&_estack),
    Reset_Handler,
};