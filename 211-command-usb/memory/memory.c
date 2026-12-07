#include "memory.h"
#include <stdio.h>
#include <stdint.h>
#include "hardware/regs/addressmap.h"
#include "pico/stdlib.h"

extern char __flash_binary_start;
extern char __flash_binary_end;
extern char __boot2_start__;
extern char __boot2_end__;
extern char __etext;
extern char __data_start__;
extern char __data_end__;
extern char __bss_start__;
extern char __bss_end__;
extern char __HeapLimit;
extern char __StackBottom;
extern char __StackTop;

static void row(const char *name, uintptr_t start, uintptr_t end)
{
    printf("%-10s 0x%08x 0x%08x %8u\n", name, (unsigned)start, (unsigned)end, (unsigned)(end - start));
}

void mem_info(void)
{
    printf("area       start      end        size\n");
    row("flash", XIP_BASE, XIP_BASE + PICO_FLASH_SIZE_BYTES);
    row("sram", SRAM_BASE, SRAM_BASE + 264 * 1024);
    row("rom", ROM_BASE, ROM_BASE + 16 * 1024);
    
    uintptr_t image_start = (uintptr_t)&__flash_binary_start;
    uintptr_t image_end = (uintptr_t)&__flash_binary_end;
    row("image", image_start, image_end);
    row("free", image_end, XIP_BASE + PICO_FLASH_SIZE_BYTES);
    
    uintptr_t boot2_start = (uintptr_t)&__boot2_start__;
    uintptr_t boot2_end = (uintptr_t)&__boot2_end__;
    row("boot2", boot2_start, boot2_end);
    
    uintptr_t etext = (uintptr_t)&__etext;
    row("text", boot2_end, etext);
    
    uintptr_t data_start = (uintptr_t)&__data_start__;
    uintptr_t data_end = (uintptr_t)&__data_end__;
    row("data flash", etext, etext + (data_end - data_start));
    row("data ram", data_start, data_end);
    
    uintptr_t bss_start = (uintptr_t)&__bss_start__;
    uintptr_t bss_end = (uintptr_t)&__bss_end__;
    row("bss", bss_start, bss_end);
    row("heap", bss_end, (uintptr_t)&__HeapLimit);
    row("stack", (uintptr_t)&__StackBottom, (uintptr_t)&__StackTop);
    
    printf("\ntotal\n");
    unsigned boot2_size = boot2_end - boot2_start;
    unsigned text_size = etext - boot2_end;
    unsigned data_size = data_end - data_start;
    unsigned flash_image = boot2_size + text_size + data_size;
    printf("  flash image %8u = boot2 %u + text %u + data %u\n", flash_image, boot2_size, text_size, data_size);
    printf("  flash free  %8u of %u\n", PICO_FLASH_SIZE_BYTES - flash_image, PICO_FLASH_SIZE_BYTES);
    
    unsigned bss_size = bss_end - bss_start;
    unsigned ram_used = data_size + bss_size;
    printf("  ram used    %8u = data %u + bss %u\n", ram_used, data_size, bss_size);
    
    unsigned heap_free = (uintptr_t)&__HeapLimit - bss_end;
    unsigned stack_free = (uintptr_t)&__StackTop - (uintptr_t)&__StackBottom;
    printf("  ram free    %8u for heap and %u for stack\n", heap_free, stack_free);
}
