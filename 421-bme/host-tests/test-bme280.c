#include "bme280-driver.h"
#include "bme280-model.h"
#include <assert.h>
#include <stdio.h>

int main() {
    bme280_model_t model;
    bme280_model_init(&model);
    bme280_t sensor = {
        .interface = &model,
        .read = bme280_model_read,
        .log = bme280_model_log,
    };
    
    assert(bme280_init(&sensor) == BME280_OK);
    assert(sensor._init == true);
    assert(bme280_check_id(&sensor) == BME280_OK);
    
    uint8_t buf[1];
    assert(bme280_read_reg(&sensor, 0xD0, buf, 1) == BME280_OK);
    assert(buf[0] == 0x60);
    
    bme280_t sensor2 = { .interface = &model, .read = bme280_model_read };
    assert(bme280_read_reg(&sensor2, 0xD0, buf, 1) == BME280_NOT_INITIALIZED);
    
    bme280_model_init(&model);
    model.regs[0xD0] = 0x00;
    bme280_t sensor3 = { .interface = &model, .read = bme280_model_read, .log = bme280_model_log };
    assert(bme280_init(&sensor3) == BME280_WRONG_DEVICE);
    assert(sensor3._init == false);
    
    printf("All tests passed\n");
    return 0;
}
