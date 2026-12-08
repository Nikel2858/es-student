#include "bme280-model.h"
#include <string.h>
#include <stdio.h>

void bme280_model_init(bme280_model_t *model) {
    memset(model->regs, 0, sizeof(model->regs));
    model->regs[0xD0] = 0x60;
    model->time = 0;
}

bool bme280_model_read(void *interface, uint8_t reg, uint8_t *buffer, size_t length) {
    bme280_model_t *model = interface;
    if (reg + length > 256) return false;
    memcpy(buffer, &model->regs[reg], length);
    return true;
}

bool bme280_model_write(void *interface, uint8_t reg, const uint8_t *data, size_t size) {
    bme280_model_t *model = interface;
    if (reg + size > 256) return false;
    memcpy(&model->regs[reg], data, size);
    return true;
}

uint64_t bme280_model_time_us(void *interface) {
    bme280_model_t *model = interface;
    model->time += 100;
    return model->time;
}

void bme280_model_log(void *interface, const char *message) {
    (void)interface;
    printf("%s\n", message);
}
