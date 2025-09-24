//
// ICM20948.h
//
// Declaration of the ICM20948 class used for control of the ICM20948
// motion sensor.
//

#ifndef ICM20948_H
#define ICM20948_H

#include <hardware/i2c.h>
#include <hardware/spi.h>
#include <string.h>
#include <stdint.h>

// basic conversion constants
#define ICM20948_G_TO_MPS2  9.80665
#define ICM20948_DPS_TO_RPS 0.017453293
#define ICM20948_RPS_TO_DPS 57.29578

// ICM20948 accelerometer and gyro
#define ICM20948_I2CADDR_DEFAULT 0x69
#define ICM20948_DEVICE_ID 0xEA

// see ICM20948 register map
#define ICM20948_WHO_AM_I                0x000
#define ICM20948_USER_CTRL               0x003
#define ICM20948_LP_CONFIG               0x005
#define ICM20948_PWR_MGMT_1              0x006
#define ICM20948_PWR_MGMT_2              0x007
#define ICM20948_INT_PIN_CFG             0x00F
#define ICM20948_INT_ENABLE              0x010
#define ICM20948_INT_ENABLE_1            0x011
#define ICM20948_INT_ENABLE_2            0x012
#define ICM20948_INT_ENABLE_3            0x013
#define ICM20948_I2C_MST_STATUS          0x017
#define ICM20948_INT_STATUS              0x019
#define ICM20948_INT_STATUS_1            0x01A
#define ICM20948_INT_STATUS_2            0x01B
#define ICM20948_INT_STATUS_3            0x01C
#define ICM20948_DELAY_TIMEH             0x028
#define ICM20948_DELAY_TIMEL             0x029
#define ICM20948_ACCEL_XOUT_H            0x02D
#define ICM20948_ACCEL_XOUT_L            0x02E
#define ICM20948_ACCEL_YOUT_H            0x02F
#define ICM20948_ACCEL_YOUT_L            0x030
#define ICM20948_ACCEL_ZOUT_H            0x031
#define ICM20948_ACCEL_ZOUT_L            0x032
#define ICM20948_GYRO_XOUT_H             0x033
#define ICM20948_GYRO_XOUT_L             0x034
#define ICM20948_GYRO_YOUT_H             0x035
#define ICM20948_GYRO_YOUT_L             0x036
#define ICM20948_GYRO_ZOUT_H             0x037
#define ICM20948_GYRO_ZOUT_L             0x038
#define ICM20948_TEMP_OUT_H              0x039
#define ICM20948_TEMP_OUT_L              0x03A
#define ICM20948_EXT_SLV_SENS_DATA_00    0x03B
#define ICM20948_EXT_SLV_SENS_DATA_01    0x03C
#define ICM20948_EXT_SLV_SENS_DATA_02    0x03D
#define ICM20948_EXT_SLV_SENS_DATA_03    0x03E
#define ICM20948_EXT_SLV_SENS_DATA_04    0x03F
#define ICM20948_EXT_SLV_SENS_DATA_05    0x040
#define ICM20948_EXT_SLV_SENS_DATA_06    0x041
#define ICM20948_EXT_SLV_SENS_DATA_07    0x042
#define ICM20948_EXT_SLV_SENS_DATA_08    0x043
#define ICM20948_EXT_SLV_SENS_DATA_09    0x044
#define ICM20948_EXT_SLV_SENS_DATA_10    0x045
#define ICM20948_EXT_SLV_SENS_DATA_11    0x046
#define ICM20948_EXT_SLV_SENS_DATA_12    0x047
#define ICM20948_EXT_SLV_SENS_DATA_13    0x048
#define ICM20948_EXT_SLV_SENS_DATA_14    0x049
#define ICM20948_EXT_SLV_SENS_DATA_15    0x04A
#define ICM20948_EXT_SLV_SENS_DATA_16    0x04B
#define ICM20948_EXT_SLV_SENS_DATA_17    0x04C
#define ICM20948_EXT_SLV_SENS_DATA_18    0x04D
#define ICM20948_EXT_SLV_SENS_DATA_19    0x04E
#define ICM20948_EXT_SLV_SENS_DATA_20    0x04F
#define ICM20948_EXT_SLV_SENS_DATA_21    0x050
#define ICM20948_EXT_SLV_SENS_DATA_22    0x051
#define ICM20948_EXT_SLV_SENS_DATA_23    0x052
#define ICM20948_FIFO_EN_1               0x066
#define ICM20948_FIFO_EN_2               0x067
#define ICM20948_FIFO_RST                0x068
#define ICM20948_FIFO_MODE               0x069
#define ICM20948_FIFO_COUNTH             0x070
#define ICM20948_FIFO_COUNTL             0x071
#define ICM20948_FIFO_R_W                0x072
#define ICM20948_DATA_RDY_STATUS         0x074
#define ICM20948_FIFO_CFG                0x076
#define ICM20948_REG_BANK_SEL_0          0x07F
#define ICM20948_SELF_TEST_X_GYRO        0x102
#define ICM20948_SELF_TEST_Y_GYRO        0x103
#define ICM20948_SELF_TEST_Z_GYRO        0x104
#define ICM20948_SELF_TEST_X_ACCEL       0x10E
#define ICM20948_SELF_TEST_Y_ACCEL       0x10F
#define ICM20948_SELF_TEST_Z_ACCEL       0x110
#define ICM20948_XA_OFFS_H               0x114
#define ICM20948_XA_OFFS_L               0x115
#define ICM20948_YA_OFFS_H               0x117
#define ICM20948_YA_OFFS_L               0x118
#define ICM20948_ZA_OFFS_H               0x11A
#define ICM20948_ZA_OFFS_L               0x11B
#define ICM20948_TIMEBASE_CORRECTION_PLL 0x128
#define ICM20948_REG_BANK_SEL_1          0x17F
#define ICM20948_GYRO_SMPLRT_DIV         0x200
#define ICM20948_GYRO_CONFIG_1           0x201
#define ICM20948_GYRO_CONFIG_2           0x202
#define ICM20948_XG_OFFS_USRH            0x203
#define ICM20948_XG_OFFS_USRL            0x204
#define ICM20948_YG_OFFS_USRH            0x205
#define ICM20948_YG_OFFS_USRL            0x206
#define ICM20948_ZG_OFFS_USRH            0x207
#define ICM20948_ZG_OFFS_USRL            0x208
#define ICM20948_ODR_ALIGN_EN            0x209
#define ICM20948_ACCEL_SMPLRT_DIV_1      0x210
#define ICM20948_ACCEL_SMPLRT_DIV_2      0x211
#define ICM20948_ACCEL_INTEL_CTRL        0x212
#define ICM20948_ACCEL_WOM_THR           0x213
#define ICM20948_ACCEL_CONFIG            0x214
#define ICM20948_ACCEL_CONFIG_2          0x215
#define ICM20948_FSYNC_CONFIG            0x252
#define ICM20948_TEMP_CONFIG             0x253
#define ICM20948_MOD_CTRL_USR            0x254
#define ICM20948_REG_BANK_SEL_2          0x27F
#define ICM20948_I2C_MST_ODR_CONFIG      0x300
#define ICM20948_I2C_MST_CTRL            0x301
#define ICM20948_I2C_MST_DELAY_CTRL      0x302
#define ICM20948_I2C_SLV0_ADDR           0x303
#define ICM20948_I2C_SLV0_REG            0x304
#define ICM20948_I2C_SLV0_CTRL           0x305
#define ICM20948_I2C_SLV0_DO             0x306
#define ICM20948_I2C_SLV1_ADDR           0x307
#define ICM20948_I2C_SLV1_REG            0x308
#define ICM20948_I2C_SLV1_CTRL           0x309
#define ICM20948_I2C_SLV1_DO             0x30A
#define ICM20948_I2C_SLV2_ADDR           0x30B
#define ICM20948_I2C_SLV2_REG            0x30C
#define ICM20948_I2C_SLV2_CTRL           0x30D
#define ICM20948_I2C_SLV2_DO             0x30E
#define ICM20948_I2C_SLV3_ADDR           0x30F
#define ICM20948_I2C_SLV3_REG            0x310
#define ICM20948_I2C_SLV3_CTRL           0x311
#define ICM20948_I2C_SLV3_DO             0x312
#define ICM20948_I2C_SLV4_ADDR           0x313
#define ICM20948_I2C_SLV4_REG            0x314
#define ICM20948_I2C_SLV4_CTRL           0x315
#define ICM20948_I2C_SLV4_DO             0x316
#define ICM20948_I2C_SLV4_DI             0x317
#define ICM20948_REG_BANK_SEL_3          0x37F

typedef enum clock_select {
    ICM20948_INTERNAL_20MHZ,
    ICM20948_PLL,
    ICM20948_STOP = 7
} icm20948_clock_select_t;

typedef enum {
    ICM20948_RANGE_250_DPS,
    ICM20948_RANGE_500_DPS,
    ICM20948_RANGE_1000_DPS,
    ICM20948_RANGE_2000_DPS
} icm20948_gyro_range_t;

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

typedef enum {
    ICM20948_RANGE_2_G,
    ICM20948_RANGE_4_G,
    ICM20948_RANGE_8_G,
    ICM20948_RANGE_16_G
} icm20948_accel_range_t;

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

typedef enum {
    ICM20948_TEMP_BAND_7932_HZ,
    ICM20948_TEMP_BAND_218_HZ,
    ICM20948_TEMP_BAND_124_HZ,
    ICM20948_TEMP_BAND_66_HZ,
    ICM20948_TEMP_BAND_34_HZ,
    ICM20948_TEMP_BAND_17_HZ,
    ICM20948_TEMP_BAND_9_HZ
} icm20948_temp_bandwidth_t;

// AK09916 magnetometer
#define AK09916_I2CADDR_DEFAULT 0x0C
#define AK09916_DEVICE_ID 0x09

// see AK09916 register map
#define AK09916_WIA1  0x000
#define AK09916_WIA2  0x001
#define AK09916_ST1   0x010
#define AK09916_HXL   0x011
#define AK09916_HXH   0x012
#define AK09916_HYL   0x013
#define AK09916_HYH   0x014
#define AK09916_HZL   0x015
#define AK09916_HZH   0x016
#define AK09916_ST2   0x018
#define AK09916_CNTL2 0x031
#define AK09916_CNTL3 0x032
#define AK09916_TS1   0x033
#define AK09916_TS2   0x034

typedef enum {
    AK09916_MODE_POWER_DOWN,
    AK09916_MODE_SINGLE,
    AK09916_MODE_10HZ,
    AK09916_MODE_20HZ = 0x4,
    AK09916_MODE_50HZ = 0x6,
    AK09916_MODE_100HZ = 0x8,
    AK09916_MODE_SELF_TEST = 0x10
} ak09916_mag_mode_t;

class ICM20948 {
 public:
    ICM20948();
    ~ICM20948();

    template <typename T>
    struct tuple {
        T x;
        T y;
        T z;
    };

    int init(i2c_inst_t *i2c,
             uint8_t icm20948_i2c_addr = ICM20948_I2CADDR_DEFAULT,
             uint8_t ak09916_i2c_addr = AK09916_I2CADDR_DEFAULT,
             bool i2c_aux_master = true, bool aux_auto_sample = true);
    int init(spi_inst_t *spi,
             uint spi_csn = PICO_DEFAULT_SPI_CSN_PIN,
             uint8_t ak09916_i2c_addr = AK09916_I2CADDR_DEFAULT,
             bool aux_auto_sample = true);

    icm20948_clock_select_t get_clock(void);
    void set_clock(icm20948_clock_select_t);

    icm20948_accel_range_t get_accel_range(void);
    void set_accel_range(icm20948_accel_range_t);

    icm20948_gyro_range_t get_gyro_range(void);
    void set_gyro_range(icm20948_gyro_range_t);

    icm20948_accel_bandwidth_t get_accel_filter_bandwidth(void);
    void set_accel_filter_bandwidth(icm20948_accel_bandwidth_t bandwidth);

    icm20948_gyro_bandwidth_t get_gyro_filter_bandwidth(void);
    void set_gyro_filter_bandwidth(icm20948_gyro_bandwidth_t bandwidth);

    ak09916_mag_mode_t get_mag_mode(void);
    void set_mag_mode(ak09916_mag_mode_t mag_mode);

    bool read(tuple<float> *accel, tuple<float> *gyro, tuple<float> *mag,
              float *temperature);

    void dump_regs(void);

 private:
    typedef struct reg_s {
        const char *name;
        uint       val;
    } reg_t;
    static reg_t icm20948_regs[];
    static reg_t ak09916_regs[];

    float temperature_;   // Last reading's temperature (C)
    tuple<float> accel_;  // Last reading's accelerometer X, Y, Z axis m/s^2
    tuple<float> gyro_;   // Last readings' gyro X, Y, Z in rad/s
    tuple<float> mag_;    // Last readings magnetometer X, Y, Z in uT

    i2c_inst_t *i2c_;
    uint8_t icm20948_i2c_addr_;
    uint8_t ak09916_i2c_addr_;
    spi_inst_t *spi_;
    uint icm20948_spi_csn_;

    uint8_t bank_;
    bool bypass_;
    bool aux_auto_sample_;

    int common_init(void);

    void set_i2c_bypass(bool bypass);
    void set_i2c_disable(bool disable);
    void config_i2c_slave_sample(void);

    uint8_t icm20948_read(uint reg_addr);
    bool icm20948_read(uint reg_addr, uint8_t *buffer, size_t len);
    void icm20948_write(uint reg_addr, uint8_t data);
    bool icm20948_write(uint reg_addr, const uint8_t *buffer, size_t len);

    uint8_t ak09916_read(uint8_t reg_addr);
    bool ak09916_read(uint8_t reg_addr, uint8_t *buffer, size_t len);
    void ak09916_write(uint8_t reg_addr, uint8_t data);
    bool ak09916_write(uint8_t reg_addr, const uint8_t *buffer, size_t len);

    static bool i2c_read(i2c_inst_t *i2c, uint8_t device_addr, uint8_t reg_addr,
                         uint8_t *buffer, size_t len);
    static bool i2c_write(i2c_inst_t *i2c, uint8_t device_addr, uint8_t reg_addr,
                          const uint8_t *buffer, size_t len);

    static bool spi_read(spi_inst_t *spi, uint csn, uint8_t reg_addr,
                         uint8_t *buffer, size_t len);
    static bool spi_write(spi_inst_t *spi, uint csn, uint8_t reg_addr,
                          const uint8_t *buffer, size_t len);
};

#endif
