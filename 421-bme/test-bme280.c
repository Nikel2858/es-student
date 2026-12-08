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
        .write = bme280_model_write,
        .time_us = bme280_model_time_us,
        .log = bme280_model_log,
    };
    
    // 1. Init
    assert(bme280_init(&sensor) == BME280_OK);
    assert(sensor._init == true);

    // 2. Init wrong device
    bme280_model_init(&model);
    model.regs[0xD0] = 0x00;
    bme280_t sensor2 = { .interface = &model, .read = bme280_model_read, .write = bme280_model_write, .time_us = bme280_model_time_us };
    assert(bme280_init(&sensor2) == BME280_WRONG_DEVICE);
    assert(sensor2._init == false);

    // 3. Check ID
    bme280_model_init(&model);
    assert(bme280_init(&sensor) == BME280_OK);
    assert(bme280_check_id(&sensor) == BME280_OK);

    // 4. Read ID
    uint8_t buf[1];
    assert(bme280_read_reg(&sensor, 0xD0, buf, 1) == BME280_OK);
    assert(buf[0] == 0x60);

    // 5. Read before init
    bme280_t sensor3 = { .interface = &model, .read = bme280_model_read, .write = bme280_model_write, .time_us = bme280_model_time_us };
    assert(bme280_read_reg(&sensor3, 0xD0, buf, 1) == BME280_NOT_INITIALIZED);

    printf("All tests passed\n");
    return 0;
}
