#include "bme280-model.h"
#include <string.h>
#include <stdio.h>

void bme280_model_init(bme280_model_t *model) {
    memset(model->regs, 0, sizeof(model->regs));
    model->regs[0xD0] = 0x60;
}

bool bme280_model_read(void *interface, uint8_t reg, uint8_t *buffer, size_t length) {
    bme280_model_t *model = interface;
    if (reg + length > 256) return false;
    memcpy(buffer, &model->regs[reg], length);
    return true;
}

void bme280_model_log(void *interface, const char *message) {
    (void)interface;
    printf("%s\n", message);
}
