# pico-ICM20948

This is a library for using the ICM20948 9-DoF accelerometer, gyro,
and magnetometer with the Raspberry Pi Pico SDK.  It supports the I2C and
SPI interfaces.  The API is described below.  See the
[examples](examples/README.md) for sample usage of the API.

![debug setup](images/debug.png "pico2_w wired to ICM20948 breakout board with pico acting as debug probe")

## API
### ICM20948()

The API is based on an object of the class ICM20948.  The first step in using
the API is to create an object of this class.  The constructor does basic
initialization and should b e followed by the init() method.

    ICM20948:ICM20948();

| Argument | Description |
|----------|-------------|
| None     |             |

| Return Value | Description |
|--------------|-------------|
| Nothing      |      |

### init()
The init function must be called before any other function in the API.  It has
two versions to support I2C and SPI.  The user must initialize the I2C or SPI
system before calling init().

#### I2C

    int ICM20948::init(i2c_inst_t *i2c, uint8_t icm20948_i2c_addr = 0x68, uint8_t ak09916_i2c_addr = 0x0C, bool i2c_aux_master = true, bool aux_auto_sample = true);

| Argument         | Description |
|------------------|-------------|
| i2c              | Pointer to I2C object used to access the I2C bus.  The default I2C object defined in the SDK is i2c_default |
| icm20948_i2c_addr | Address of ICM20948 on the I2C bus |
| ak09916_i2c_addr  | Address of AK09916 on the I2C bus |
| i2c_aux_master   | Use ICM20948 as auxiliary I2C bus master as opposed to pass-through mode where the primary I2C is logically connected to the auxiliary bus and the Pico is the master. Generally should be true. |
| aux_auto_sample  | Autosample the auxiliary I2C bus using the ICM20948 I2C master as opposed to manual sampling initiated by the Pico.  This is only valid when i2c_aux_master is true and generally should be true for efficiency. |

| Return Value | Description |
|--------------|-------------|
| 0            | success     |
| 2            | ICM20948 was not found |
| 3            | AK09916 was not found |

#### SPI

    int ICM20948::init(spi_inst_t *spi, uint spi_csn = PICO_DEFAULT_SPI_CSN_PIN, uint8_t ak09916_i2c_addr = 0x0C, bool aux_auto_sample = true);

| Argument        | Description |
|-----------------|-------------|
| spi             | Pointer to SPI object used to access the SPI bus.  The default SPI object defined in the SDK is spi_default |
| spi_csn         | GPIO used as the chip select for the ICM20948 |
| ak09916_i2c_addr | Address of AK09916 on the I2C bus |
| aux_auto_sample | Autosample the auxiliary I2C bus using the ICM20948 I2C master as opposed to manual sampling initiated by the Pico.  It generally should be true for efficiency. |

| Return Value | Description |
|--------------|-------------|
| 0            | success     |
| 2            | ICM20948 was not found |
| 3            | AK09916 was not found |

### icm20948_clock_select_t

    typedef enum clock_select {
        ICM20948_INTERNAL_20MHz,
        ICM20948_PLL,
        ICM20948_STOP = 7
    } icm20948_clock_select_t;

### get_clock()

Get the currently programmed clock source as one of the enumerated values of
type icm20948_clock_select_t.

    icm20948_clock_select_t ICM20948::get_clock(void);

| Argument | Description |
|----------|-------------|
| None     |             |

| Return Value | Description |
|--------------|-------------|
|              | Current clock source |

### set_clock()

Program the clock source for the sensors.  The new clock should be one of the
enumerated values of type icm20948_clock_select_t.

    void ICM20948::set_clock(icm20948_clock_select_t new_clock);


| Argument  | Description |
|-----------|-------------|
| new_clock | New clock source |

| Return Value | Description |
|--------------|-------------|
| Nothing      |             |

### icm20948_accel_range_t

    typedef enum {
        ICM20948_RANGE_2_G,
        ICM20948_RANGE_4_G,
        ICM20948_RANGE_8_G,
        ICM20948_RANGE_16_G
    } icm20948_accel_range_t;

### get_accel_range()

Get the currently programmed accelerometer range as one of the enumerated
values of type icm20948_accel_range_t

    icm20948_accel_range_t ICM20948::get_accel_range(void);

| Argument | Description |
|----------|-------------|
| None     |             |

| Return Value | Description |
|--------------|-------------|
|              | Current accelerometer range |

### set_accel_range()

Program the ICM20948 to the user specified range.  The range should be one of
the enumerated values of type icm20948_accel_range_t

    void ICM20948::set_accel_range(icm20948_accel_range_t new_range);

| Argument | Description |
|----------|-------------|
| new_range | new range to which the ICM20948 should be programmed |

| Return Value | Description |
|--------------|-------------|
| Nothing      |             |

### icm20948_gyro_range_t

    typedef enum {
        ICM20948_RANGE_250_DPS,
        ICM20948_RANGE_500_DPS,
        ICM20948_RANGE_1000_DPS,
        ICM20948_RANGE_2000_DPS
    } icm20948_gyro_range_t;

### get_gyro_range()

Get the currently programmed gyro range as one of the enumerated values of type
icm20948_gyro_range_t

    icm20948_gyro_range_t ICM20948::get_gyro_range(void);

| Argument | Description |
|----------|-------------|
| None     |             |

| Return Value | Description |
|--------------|-------------|
|              | Current gyro range |

### set_gyro_range()

Program the ICM20948 to the user specified range.  The range should be one
of the enumerated values of type icm20948_accel_range_t

    void ICM20948::set_gyro_range(icm20948_gyro_range_t new_range);

| Argument | Description |
|----------|-------------|
| new_range | new range to which the ICM20948 should be programmed |

| Return Value | Description |
|--------------|-------------|
| Nothing      |             |

### icm20948_accel_bandwidth_t

    typedef enum {
        ICM20948_ACCEL_BAND_1248_HZ,
        ICM20948_ACCEL_BAND_265_HZ=0b1001,
        ICM20948_ACCEL_BAND_136_HZ,
        ICM20948_ACCEL_BAND_69_HZ,
        ICM20948_ACCEL_BAND_34_HZ,
        ICM20948_ACCEL_BAND_17_HZ,
        ICM20948_ACCEL_BAND_8_HZ,
        ICM20948_ACCEL_BAND_499_HZ
    } icm20948_accel_bandwidth_t;

### get_accel_filter_bandwidth()

Get the current accelerometer filter bandwidth as one of the enumerated values
of type icm20948_accel_bandwidth_t

    icm20948_accel_bandwidth_t ICM20948::get_accel_filter_bandwidth(void);

| Argument | Description |
|----------|-------------|
| None     |             |

| Return Value | Description |
|--------------|-------------|
|              | The accelerometer bandwidth setting |

### set_accel_filter_bandwidth()

Program the accelerometer filter bandwidth as one of the enumerated values of
type icm20948_accel_bandwidth_t

    void ICM20948::set_accel_filter_bandwidth(icm20948_accel_bandwidth_t bandwidth);

| Argument | Description |
|----------|-------------|
| bandwidth | new bandwidth foer the accelerometer |

| Return Value | Description |
|--------------|-------------|
| Nothing      |             |

### icm20948_gyro_bandwidth_t

    typedef enum {
        ICM20948_GYRO_BAND_12316_HZ,
        ICM20948_GYRO_BAND_230_HZ=0b1000,
        ICM20948_GYRO_BAND_188_HZ,
        ICM20948_GYRO_BAND_154_HZ,
        ICM20948_GYRO_BAND_73_HZ,
        ICM20948_GYRO_BAND_36_HZ,
        ICM20948_GYRO_BAND_18_HZ,
        ICM20948_GYRO_BAND_9_HZ,
        ICM20948_GYRO_BAND_377_HZ
    } icm20948_gyro_bandwidth_t;

### get_gyro_filter_bandwidth()

Get the current gyro filter bandwidth as one of the enumerated values of type
icm20948_gyro_bandwidth_t

    icm20948_gyro_bandwidth_t ICM20948::get_gyro_filter_bandwidth(void);

| Argument | Description |
|----------|-------------|
| None     |             |

| Return Value | Description |
|--------------|-------------|
|              | The gyro bandwidth setting |


### set_gyro_filter_bandwidth()

    ICM20948::set_gyro_filter_bandwidth(icm20948_gyro_bandwidth_t bandwidth);

| Argument | Description |
|----------|-------------|
| bandwidth | new bandwidth for the gyro |

| Return Value | Description |
|--------------|-------------|
| Nothing      |             |

### ak09916_mag_mode_t

    typedef enum {
        AK09916_MODE_POWER_DOWN,
        AK09916_MODE_SINGLE,
        AK09916_MODE_8HZ,
        AK09916_MODE_EXT_TRIG = 0x4,
        AK09916_MODE_100HZ = 0x6,
        AK09916_MODE_SELF_TEST = 0x8,
        AK09916_MODE_FUSE_ROM = 0xf
    } ak09916_mag_mode_t;

### get_mag_mode()

Get the currently programmed mode of the AK09916 magnetometer as one
of the enumerated values of type ak09916_mag_mode_t

    ak09916_mag_mode_t ICM20948::get_mag_mode(void);

| Argument | Description |
|----------|-------------|
| None     |             |

| Return Value | Description |
|--------------|-------------|
|              | The magnetometer mode |

### set_mag_mode() 

Program the mode of the AK09916 magnetometer.  The mode should be one of the
enumerated values of type ak09916_mag_mode_t.

    void ICM20948::set_mag_mode(ak09916_mag_mode_t mag_mode);

| Argument | Description |
|----------|-------------|
| mag_mode | new mode for the magnetometer |

| Return Value | Description |
|--------------|-------------|
| Nothing      |             |

### tuple

    template <typename T>
    struct tuple {
        T x;
        T y;
        T z;
    };

### read()

Read the latest sensor data from the ICM20948 and write it to the user
provided structures.  Any structure pointer which is NULL will be ignored.

    bool ICM20948::read(tuple<float> *accel, tuple<float> *gyro, tuple<float> *mag, float *temperature);

| Argument | Description |
|----------|-------------|
| accel    | User allocated structure to hold the latest values of X, Y, and Z from the accelerometer in units of meters per second squared|
| gyro     | User allocated structure to hold the latest values of X, Y, and Z from the gyro |
| mag      | User allocated structure to hold the latest values of X, Y, and Z from the magnetometer |
| temperature | Pointer to location to hold the latest temperature reading in units of degrees farenheit |

| Return Value | Description |
|--------------|-------------|
| true         | New data was available |
| false        | New data was not available (returned data is unchanged from previous read) |

### dump_regs()

Dump the values of all registers of the ICM20948 and AK09916 to stdout

    void ICM20948::dump_regs(void);

| Argument | Description |
|----------|-------------|
| None     |             |

| Return Value | Description |
|--------------|-------------|
| Nothing      |             |
