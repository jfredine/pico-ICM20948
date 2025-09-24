//
// Example use of the ICM20948 orientation sensor.
// This is for doing calibration of the sensor using motion sensor calibration
// tool at https://github.com/PaulStoffregen/MotionCal.  See the write up
// from Adafruit at https://learn.adafruit.com/adafruit-sensorlab-magnetometer-calibration/magnetic-calibration-with-motioncal
// or PJRC at https://www.pjrc.com/store/prop_shield.html.  Attempting AHRS
// without proper magnetic compensation will yield poor results.
//
// Copyright 2025  John Fredine
//

#include "ICM20948.h"

#include <stdio.h>
#include <stdint.h>
#include "hardware/gpio.h"
#include "hardware/i2c.h"
#include "hardware/spi.h"
#include "pico/binary_info.h"
#include "pico/stdio.h"
#include "pico/time.h"

ICM20948 icm20948;

int main() {
    bi_decl(bi_program_description("ICM20948 sensor calibration example"));

    stdio_init_all();

#ifdef IFC_SPI
    spi_init(spi_default, 1000000);
    gpio_set_function(PICO_DEFAULT_SPI_SCK_PIN, GPIO_FUNC_SPI);
    gpio_set_function(PICO_DEFAULT_SPI_RX_PIN, GPIO_FUNC_SPI);
    gpio_set_function(PICO_DEFAULT_SPI_TX_PIN, GPIO_FUNC_SPI);
    bi_decl(bi_3pins_with_func(PICO_DEFAULT_SPI_SCK_PIN,
                               PICO_DEFAULT_SPI_RX_PIN,
                               PICO_DEFAULT_SPI_TX_PIN,
                               GPIO_FUNC_SPI));

    gpio_init(PICO_DEFAULT_SPI_CSN_PIN);
    gpio_set_dir(PICO_DEFAULT_SPI_CSN_PIN, GPIO_OUT);
    gpio_put(PICO_DEFAULT_SPI_CSN_PIN, 1);
    bi_decl(bi_1pin_with_name(PICO_DEFAULT_SPI_CSN_PIN, "SPI CS"));

    int retval = icm20948.init(spi_default);
#else
    i2c_init(i2c_default, 400000);
    gpio_set_function(PICO_DEFAULT_I2C_SDA_PIN, GPIO_FUNC_I2C);
    gpio_set_function(PICO_DEFAULT_I2C_SCL_PIN, GPIO_FUNC_I2C);
    gpio_pull_up(PICO_DEFAULT_I2C_SDA_PIN);
    gpio_pull_up(PICO_DEFAULT_I2C_SCL_PIN);
    bi_decl(bi_2pins_with_func(PICO_DEFAULT_I2C_SDA_PIN,
                               PICO_DEFAULT_I2C_SCL_PIN, GPIO_FUNC_I2C));

    int retval = icm20948.init(i2c_default);
#endif

    if (retval != 0) {
        if (retval == 1) {
            puts("Failed to locate ICM20948 I2C address");
            while (1) sleep_ms(10);
        } else if (retval == 2) {
            puts("Failed to identify ICM20948");
            while (1) sleep_ms(10);
        } else if (retval == 3) {
            puts("Failed to identify AK8963");
            while (1) sleep_ms(10);
        } else {
            puts("Unknown initialization error");
            while (1) sleep_ms(10);
        }
    }

    ICM20948::tuple<float> accel, gyro, mag;
    float temperature;

    while (1) {
        icm20948.read(&accel, &gyro, &mag, &temperature);

        printf("Raw:%d,%d,%d,%d,%d,%d,%d,%d,%d\n",
               static_cast<int>(accel.x * 8192 / 9.8),
               static_cast<int>(accel.y * 8192 / 9.8),
               static_cast<int>(accel.z * 8192 / 9.8),
               static_cast<int>(gyro.x * ICM20948_RPS_TO_DPS * 16),
               static_cast<int>(gyro.y * ICM20948_RPS_TO_DPS * 16),
               static_cast<int>(gyro.z * ICM20948_RPS_TO_DPS * 16),
               static_cast<int>(mag.x * 10),
               static_cast<int>(mag.y * 10),
               static_cast<int>(mag.z * 10));

        sleep_ms(25);
    }
}
