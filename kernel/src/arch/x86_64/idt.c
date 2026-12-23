#include "arch/x86_64/idt.h"

#include <stdint.h>

// 64-bit code segment selector in the GDT (set up by Limine)
#define KERNEL_CS 0x28

// present, ring 0, 64-bit interrupt gate
#define IDT_INTERRUPT_GATE 0x8E

struct gate_desc {
    uint16_t isr_low;
    uint16_t selector;      // code segment selector
    uint8_t ist;            // interrupt stack table index (0 = current stack)
    uint8_t attributes;     // gate type, privilege level, present bit
    uint16_t isr_mid;
    uint32_t isr_high;
    uint32_t reserved;
} __attribute__((packed));

struct idtr {
    uint16_t limit;         // offset of the last byte (size in bytes - 1)
    uint64_t base;          // start address
} __attribute__((packed));

static struct gate_desc idt[256];

extern void *isr_table[];

static void idt_set_desc(int vector, void *isr) {
    struct gate_desc *desc = &idt[vector];

    desc->isr_low = (uint64_t)isr & 0xFFFF;
    desc->selector = KERNEL_CS;
    desc->ist = 0;
    desc->attributes = IDT_INTERRUPT_GATE;
    desc->isr_mid = ((uint64_t)isr >> 16) & 0xFFFF;
    desc->isr_high = (uint64_t)isr >> 32;
    desc->reserved = 0;
}

void idt_init(void) {
    for (int vector = 0; vector < 32; vector++) {
        idt_set_desc(vector, isr_table[vector]);
    }

    struct idtr idtr = {
        .limit = sizeof(idt) - 1,
        .base = (uint64_t)idt,
    };
    __asm__ volatile ("lidt %0" : : "m"(idtr));
}
