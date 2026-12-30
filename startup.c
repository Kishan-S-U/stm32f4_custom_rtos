#include <stdint.h>

extern uint32_t _estack;
extern uint32_t _sidata;
extern uint32_t _sdata;
extern uint32_t _edata;
extern uint32_t _sbss;
extern uint32_t _ebss;

int main(void);

void Reset_Handler(void);
void Default_Handler(void);

/* Weak aliases so your future RTOS can override them in another file */
void NMI_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void)  __attribute__((weak, alias("Default_Handler")));
void MemManage_Handler(void)  __attribute__((weak, alias("Default_Handler")));
void BusFault_Handler(void)   __attribute__((weak, alias("Default_Handler")));
void UsageFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void)     __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void)    __attribute__((weak, alias("Default_Handler")));

/* Vector table placed at 0x08000000 by linker.ld */
__attribute__((section(".isr_vector")))
const uint32_t vector_table[16] = {
    (uint32_t)&_estack,         /* 0: Initial Stack Pointer */
    (uint32_t)Reset_Handler,    /* 1: Reset */
    (uint32_t)NMI_Handler,      /* 2: NMI */
    (uint32_t)HardFault_Handler,/* 3: HardFault */
    (uint32_t)MemManage_Handler,/* 4: MemManage */
    (uint32_t)BusFault_Handler, /* 5: BusFault */
    (uint32_t)UsageFault_Handler,/* 6: UsageFault */
    0, 0, 0, 0,                 /* 7-10: Reserved */
    (uint32_t)SVC_Handler,      /* 11: SVCall (RTOS syscall) */
    0, 0,                       /* 12-13: DebugMon, Reserved */
    (uint32_t)PendSV_Handler,   /* 14: PendSV (RTOS context switch) */
    (uint32_t)SysTick_Handler   /* 15: SysTick (RTOS tick) */
};

void Reset_Handler(void) {
    /* 1. Copy .data from Flash to SRAM */
    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;
    while (dst < &_edata) {
        *dst++ = *src++;
    }

    /* 2. Zero-initialize .bss in SRAM */
    dst = &_sbss;
    while (dst < &_ebss) {
        *dst++ = 0;
    }

    /* 3. Jump to C application */
    main();

    /* Trap CPU if main() ever returns */
    while (1);
}

void Default_Handler(void) {
    while (1);
}