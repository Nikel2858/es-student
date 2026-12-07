#include "memory.h"
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include "hardware/regs/addressmap.h"
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "device.h"
#include "command.h"
#include "led.h"

extern int main(void);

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

uint32_t data_variable = 100;
uint32_t bss_variable;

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

void fw_info(void)
{
    data_variable++;
    bss_variable++;

    uint32_t stack_variable = 1946;
    uint32_t *heap_variable = malloc(sizeof(uint32_t));

    if (heap_variable != NULL)
    {
        *heap_variable = 1951;
    }

    printf("object          address     value\n");

    uintptr_t main_addr = (uintptr_t)main;
    uintptr_t main_clean = main_addr & ~1u;
    printf("main            0x%08x  0x%04x\n", (unsigned)main_addr, *(uint16_t *)main_clean);

    uintptr_t fw_info_addr = (uintptr_t)fw_info;
    uintptr_t fw_info_clean = fw_info_addr & ~1u;
    printf("fw_info         0x%08x  0x%04x\n", (unsigned)fw_info_addr, *(uint16_t *)fw_info_clean);

    printf("commands        0x%08x\n", (unsigned)(uintptr_t)commands);

    for (uint i = 0; i < command_count; i++)
    {
        printf("- %-12s  0x%08x\n", commands[i].name, (unsigned)(uintptr_t)commands[i].handler);
    }

    printf("DEVICE_PROJECT  0x%08x  %s\n", (unsigned)(uintptr_t)DEVICE_PROJECT, DEVICE_PROJECT);
    printf("DEVICE_BOARD    0x%08x  %s\n", (unsigned)(uintptr_t)DEVICE_BOARD, DEVICE_BOARD);
    printf("data_variable   0x%08x  %u\n", (unsigned)(uintptr_t)&data_variable, data_variable);
    printf("bss_variable    0x%08x  %u\n", (unsigned)(uintptr_t)&bss_variable, bss_variable);
    printf("stack_variable  0x%08x  %u\n", (unsigned)(uintptr_t)&stack_variable, stack_variable);
    
    if (heap_variable != NULL)
    {
        printf("heap_variable   0x%08x  %u\n", (unsigned)(uintptr_t)heap_variable, *heap_variable);
        free(heap_variable);
    }
    else
    {
        printf("heap_variable   NULL\n");
    }
}

void boot_info(void)
{
    #define VECTOR_TABLE 0x10000100
    const uint32_t *vectors = (const uint32_t *)VECTOR_TABLE;

    uint32_t stack_top = vectors[0];
    uint32_t reset_handler = vectors[1];

    volatile uint32_t *gpio_in = (volatile uint32_t *)0xd0000004;
    uint32_t led_bit = (*gpio_in >> led_pin()) & 1u;

    printf("vector table   0x%08x\n", VECTOR_TABLE);
    printf("  stack top    0x%08x\n", stack_top);
    printf("  reset        0x%08x\n", reset_handler);
    printf("  reset (even) 0x%08x\n", reset_handler & ~1u);
    printf("gpio in        0xd0000004\n");
    printf("  led bit      %u\n", led_bit);
    printf("  gpio_get     %u\n", gpio_get(led_pin()));
}
