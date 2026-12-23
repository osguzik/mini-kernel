#ifndef ARCH_X86_64_CPU_H
#define ARCH_X86_64_CPU_H

// Halt and catch fire function.
__attribute__((noreturn))
static inline void hcf(void) {
    for (;;) {
        __asm__ volatile ("hlt");
    }
}

#endif // !ARCH_X86_64_CPU_H
