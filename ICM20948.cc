//
// ICM20948.cc
//
// Implementation of the ICM20948 class used for basic control of the ICM20948
// motion sensor.
//

#include "ICM20948.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <pico/stdlib.h>
#include <hardware/i2c.h>
#include <hardware/spi.h>


ICM20948::reg_t ICM20948::icm20948_regs[] = {
    {"ICM20948_WHO_AM_I",                ICM20948_WHO_AM_I},
    {"ICM20948_USER_CTRL",               ICM20948_USER_CTRL},
    {"ICM20948_LP_CONFIG",               ICM20948_LP_CONFIG},
    {"ICM20948_PWR_MGMT_1",              ICM20948_PWR_MGMT_1},
    {"ICM20948_PWR_MGMT_2",              ICM20948_PWR_MGMT_2},
    {"ICM20948_INT_PIN_CFG",             ICM20948_INT_PIN_CFG},
    {"ICM20948_INT_ENABLE",              ICM20948_INT_ENABLE},
    {"ICM20948_INT_ENABLE_1",            ICM20948_INT_ENABLE_1},
    {"ICM20948_INT_ENABLE_2",            ICM20948_INT_ENABLE_2},
    {"ICM20948_INT_ENABLE_3",            ICM20948_INT_ENABLE_3},
    {"ICM20948_I2C_MST_STATUS",          ICM20948_I2C_MST_STATUS},
    {"ICM20948_INT_STATUS",              ICM20948_INT_STATUS},
    {"ICM20948_INT_STATUS_1",            ICM20948_INT_STATUS_1},
    {"ICM20948_INT_STATUS_2",            ICM20948_INT_STATUS_2},
    {"ICM20948_INT_STATUS_3",            ICM20948_INT_STATUS_3},
    {"ICM20948_DELAY_TIMEH",             ICM20948_DELAY_TIMEH},
    {"ICM20948_DELAY_TIMEL",             ICM20948_DELAY_TIMEL},
    {"ICM20948_ACCEL_XOUT_H",            ICM20948_ACCEL_XOUT_H},
    {"ICM20948_ACCEL_XOUT_L",            ICM20948_ACCEL_XOUT_L},
    {"ICM20948_ACCEL_YOUT_H",            ICM20948_ACCEL_YOUT_H},
    {"ICM20948_ACCEL_YOUT_L",            ICM20948_ACCEL_YOUT_L},
    {"ICM20948_ACCEL_ZOUT_H",            ICM20948_ACCEL_ZOUT_H},
    {"ICM20948_ACCEL_ZOUT_L",            ICM20948_ACCEL_ZOUT_L},
    {"ICM20948_GYRO_XOUT_H",             ICM20948_GYRO_XOUT_H},
    {"ICM20948_GYRO_XOUT_L",             ICM20948_GYRO_XOUT_L},
    {"ICM20948_GYRO_YOUT_H",             ICM20948_GYRO_YOUT_H},
    {"ICM20948_GYRO_YOUT_L",             ICM20948_GYRO_YOUT_L},
    {"ICM20948_GYRO_ZOUT_H",             ICM20948_GYRO_ZOUT_H},
    {"ICM20948_GYRO_ZOUT_L",             ICM20948_GYRO_ZOUT_L},
    {"ICM20948_TEMP_OUT_H",              ICM20948_TEMP_OUT_H},
    {"ICM20948_TEMP_OUT_L",              ICM20948_TEMP_OUT_L},
    {"ICM20948_EXT_SLV_SENS_DATA_00",    ICM20948_EXT_SLV_SENS_DATA_00},
    {"ICM20948_EXT_SLV_SENS_DATA_01",    ICM20948_EXT_SLV_SENS_DATA_01},
    {"ICM20948_EXT_SLV_SENS_DATA_02",    ICM20948_EXT_SLV_SENS_DATA_02},
    {"ICM20948_EXT_SLV_SENS_DATA_03",    ICM20948_EXT_SLV_SENS_DATA_03},
    {"ICM20948_EXT_SLV_SENS_DATA_04",    ICM20948_EXT_SLV_SENS_DATA_04},
    {"ICM20948_EXT_SLV_SENS_DATA_05",    ICM20948_EXT_SLV_SENS_DATA_05},
    {"ICM20948_EXT_SLV_SENS_DATA_06",    ICM20948_EXT_SLV_SENS_DATA_06},
    {"ICM20948_EXT_SLV_SENS_DATA_07",    ICM20948_EXT_SLV_SENS_DATA_07},
    {"ICM20948_EXT_SLV_SENS_DATA_08",    ICM20948_EXT_SLV_SENS_DATA_08},
    {"ICM20948_EXT_SLV_SENS_DATA_09",    ICM20948_EXT_SLV_SENS_DATA_09},
    {"ICM20948_EXT_SLV_SENS_DATA_10",    ICM20948_EXT_SLV_SENS_DATA_10},
    {"ICM20948_EXT_SLV_SENS_DATA_11",    ICM20948_EXT_SLV_SENS_DATA_11},
    {"ICM20948_EXT_SLV_SENS_DATA_12",    ICM20948_EXT_SLV_SENS_DATA_12},
    {"ICM20948_EXT_SLV_SENS_DATA_13",    ICM20948_EXT_SLV_SENS_DATA_13},
    {"ICM20948_EXT_SLV_SENS_DATA_14",    ICM20948_EXT_SLV_SENS_DATA_14},
    {"ICM20948_EXT_SLV_SENS_DATA_15",    ICM20948_EXT_SLV_SENS_DATA_15},
    {"ICM20948_EXT_SLV_SENS_DATA_16",    ICM20948_EXT_SLV_SENS_DATA_16},
    {"ICM20948_EXT_SLV_SENS_DATA_17",    ICM20948_EXT_SLV_SENS_DATA_17},
    {"ICM20948_EXT_SLV_SENS_DATA_18",    ICM20948_EXT_SLV_SENS_DATA_18},
    {"ICM20948_EXT_SLV_SENS_DATA_19",    ICM20948_EXT_SLV_SENS_DATA_19},
    {"ICM20948_EXT_SLV_SENS_DATA_20",    ICM20948_EXT_SLV_SENS_DATA_20},
    {"ICM20948_EXT_SLV_SENS_DATA_21",    ICM20948_EXT_SLV_SENS_DATA_21},
    {"ICM20948_EXT_SLV_SENS_DATA_22",    ICM20948_EXT_SLV_SENS_DATA_22},
    {"ICM20948_EXT_SLV_SENS_DATA_23",    ICM20948_EXT_SLV_SENS_DATA_23},
    {"ICM20948_FIFO_EN_1",               ICM20948_FIFO_EN_1},
    {"ICM20948_FIFO_EN_2",               ICM20948_FIFO_EN_2},
    {"ICM20948_FIFO_RST",                ICM20948_FIFO_RST},
    {"ICM20948_FIFO_MODE",               ICM20948_FIFO_MODE},
    {"ICM20948_FIFO_COUNTH",             ICM20948_FIFO_COUNTH},
    {"ICM20948_FIFO_COUNTL",             ICM20948_FIFO_COUNTL},
    {"ICM20948_FIFO_R_W",                ICM20948_FIFO_R_W},
    {"ICM20948_DATA_RDY_STATUS",         ICM20948_DATA_RDY_STATUS},
    {"ICM20948_FIFO_CFG",                ICM20948_FIFO_CFG},
    {"ICM20948_REG_BANK_SEL_0",          ICM20948_REG_BANK_SEL_0},
    {"ICM20948_SELF_TEST_X_GYRO",        ICM20948_SELF_TEST_X_GYRO},
    {"ICM20948_SELF_TEST_Y_GYRO",        ICM20948_SELF_TEST_Y_GYRO},
    {"ICM20948_SELF_TEST_Z_GYRO",        ICM20948_SELF_TEST_Z_GYRO},
    {"ICM20948_SELF_TEST_X_ACCEL",       ICM20948_SELF_TEST_X_ACCEL},
    {"ICM20948_SELF_TEST_Y_ACCEL",       ICM20948_SELF_TEST_Y_ACCEL},
    {"ICM20948_SELF_TEST_Z_ACCEL",       ICM20948_SELF_TEST_Z_ACCEL},
    {"ICM20948_XA_OFFS_H",               ICM20948_XA_OFFS_H},
    {"ICM20948_XA_OFFS_L",               ICM20948_XA_OFFS_L},
    {"ICM20948_YA_OFFS_H",               ICM20948_YA_OFFS_H},
    {"ICM20948_YA_OFFS_L",               ICM20948_YA_OFFS_L},
    {"ICM20948_ZA_OFFS_H",               ICM20948_ZA_OFFS_H},
    {"ICM20948_ZA_OFFS_L",               ICM20948_ZA_OFFS_L},
    {"ICM20948_TIMEBASE_CORRECTION_PLL", ICM20948_TIMEBASE_CORRECTION_PLL},
    {"ICM20948_REG_BANK_SEL_1",          ICM20948_REG_BANK_SEL_1},
    {"ICM20948_GYRO_SMPLRT_DIV",         ICM20948_GYRO_SMPLRT_DIV},
    {"ICM20948_GYRO_CONFIG_1",           ICM20948_GYRO_CONFIG_1},
    {"ICM20948_GYRO_CONFIG_2",           ICM20948_GYRO_CONFIG_2},
    {"ICM20948_XG_OFFS_USRH",            ICM20948_XG_OFFS_USRH},
    {"ICM20948_XG_OFFS_USRL",            ICM20948_XG_OFFS_USRL},
    {"ICM20948_YG_OFFS_USRH",            ICM20948_YG_OFFS_USRH},
    {"ICM20948_YG_OFFS_USRL",            ICM20948_YG_OFFS_USRL},
    {"ICM20948_ZG_OFFS_USRH",            ICM20948_ZG_OFFS_USRH},
    {"ICM20948_ZG_OFFS_USRL",            ICM20948_ZG_OFFS_USRL},
    {"ICM20948_ODR_ALIGN_EN",            ICM20948_ODR_ALIGN_EN},
    {"ICM20948_ACCEL_SMPLRT_DIV_1",      ICM20948_ACCEL_SMPLRT_DIV_1},
    {"ICM20948_ACCEL_SMPLRT_DIV_2",      ICM20948_ACCEL_SMPLRT_DIV_2},
    {"ICM20948_ACCEL_INTEL_CTRL",        ICM20948_ACCEL_INTEL_CTRL},
    {"ICM20948_ACCEL_WOM_THR",           ICM20948_ACCEL_WOM_THR},
    {"ICM20948_ACCEL_CONFIG",            ICM20948_ACCEL_CONFIG},
    {"ICM20948_ACCEL_CONFIG_2",          ICM20948_ACCEL_CONFIG_2},
    {"ICM20948_FSYNC_CONFIG",            ICM20948_FSYNC_CONFIG},
    {"ICM20948_TEMP_CONFIG",             ICM20948_TEMP_CONFIG},
    {"ICM20948_MOD_CTRL_USR",            ICM20948_MOD_CTRL_USR},
    {"ICM20948_REG_BANK_SEL_2",          ICM20948_REG_BANK_SEL_2},
    {"ICM20948_I2C_MST_ODR_CONFIG",      ICM20948_I2C_MST_ODR_CONFIG},
    {"ICM20948_I2C_MST_CTRL",            ICM20948_I2C_MST_CTRL},
    {"ICM20948_I2C_MST_DELAY_CTRL",      ICM20948_I2C_MST_DELAY_CTRL},
    {"ICM20948_I2C_SLV0_ADDR",           ICM20948_I2C_SLV0_ADDR},
    {"ICM20948_I2C_SLV0_REG",            ICM20948_I2C_SLV0_REG},
    {"ICM20948_I2C_SLV0_CTRL",           ICM20948_I2C_SLV0_CTRL},
    {"ICM20948_I2C_SLV0_DO",             ICM20948_I2C_SLV0_DO},
    {"ICM20948_I2C_SLV1_ADDR",           ICM20948_I2C_SLV1_ADDR},
    {"ICM20948_I2C_SLV1_REG",            ICM20948_I2C_SLV1_REG},
    {"ICM20948_I2C_SLV1_CTRL",           ICM20948_I2C_SLV1_CTRL},
    {"ICM20948_I2C_SLV1_DO",             ICM20948_I2C_SLV1_DO},
    {"ICM20948_I2C_SLV2_ADDR",           ICM20948_I2C_SLV2_ADDR},
    {"ICM20948_I2C_SLV2_REG",            ICM20948_I2C_SLV2_REG},
    {"ICM20948_I2C_SLV2_CTRL",           ICM20948_I2C_SLV2_CTRL},
    {"ICM20948_I2C_SLV2_DO",             ICM20948_I2C_SLV2_DO},
    {"ICM20948_I2C_SLV3_ADDR",           ICM20948_I2C_SLV3_ADDR},
    {"ICM20948_I2C_SLV3_REG",            ICM20948_I2C_SLV3_REG},
    {"ICM20948_I2C_SLV3_CTRL",           ICM20948_I2C_SLV3_CTRL},
    {"ICM20948_I2C_SLV3_DO",             ICM20948_I2C_SLV3_DO},
    {"ICM20948_I2C_SLV4_ADDR",           ICM20948_I2C_SLV4_ADDR},
    {"ICM20948_I2C_SLV4_REG",            ICM20948_I2C_SLV4_REG},
    {"ICM20948_I2C_SLV4_CTRL",           ICM20948_I2C_SLV4_CTRL},
    {"ICM20948_I2C_SLV4_DO",             ICM20948_I2C_SLV4_DO},
    {"ICM20948_I2C_SLV4_DI",             ICM20948_I2C_SLV4_DI},
    {"ICM20948_REG_BANK_SEL_3",          ICM20948_REG_BANK_SEL_3},
    {nullptr,                            0}
};


ICM20948::reg_t ICM20948::ak09916_regs[] = {
    {"AK09916_WIA1",  AK09916_WIA1},
    {"AK09916_WIA2",  AK09916_WIA2},
    {"AK09916_ST1",   AK09916_ST1},
    {"AK09916_HXL",   AK09916_HXL},
    {"AK09916_HXH",   AK09916_HXH},
    {"AK09916_HYL",   AK09916_HYL},
    {"AK09916_HYH",   AK09916_HYH},
    {"AK09916_HZL",   AK09916_HZL},
    {"AK09916_HZH",   AK09916_HZH},
    {"AK09916_ST2",   AK09916_ST2},
    {"AK09916_CNTL2", AK09916_CNTL2},
    {"AK09916_CNTL3", AK09916_CNTL3},
    {"AK09916_TS1",   AK09916_TS1},
    {"AK09916_TS2",   AK09916_TS2},
    {nullptr,         0}
};


//
// ICM20948::ICM20948
//
// Arguments: None
//
// Returns: Nothing
//
// Constructor which does basic initialization
//

ICM20948::ICM20948(void) {
    icm20948_i2c_addr_ = ICM20948_I2CADDR_DEFAULT;
    i2c_ = i2c0;
    ak09916_i2c_addr_ = AK09916_I2CADDR_DEFAULT;
    bank_ = 0xff;
    bypass_ = false;
    aux_auto_sample_ = true;
}

ICM20948::~ICM20948(void) {}

//
// ICM20948::dump_regs
//
// Arguments: None
//
// Returns: Nothing
//
// Dump the values of all registers of the ICM20948 and AK09916 to stdout
//

void ICM20948::dump_regs() {
    reg_t *regs_iter;
    uint8_t u;

    for (regs_iter = icm20948_regs; regs_iter->name != nullptr; regs_iter++) {
        uint8_t u = icm20948_read(regs_iter->val);
        printf("%s(0x%02x) = 0x%02x\n",
               regs_iter->name, regs_iter->val, (uint)u);
    }

    for (regs_iter = ak09916_regs; regs_iter->name != nullptr; regs_iter++) {
        uint8_t u = icm20948_read(regs_iter->val);
        printf("%s(0x%02x) = 0x%02x\n",
               regs_iter->name, regs_iter->val, (uint)u);
    }
}

//
// ICM20948::init
//
// Arguments: i2c -- pointer to I2C object used to access the I2C bus
//            icm20948_i2c_addr -- Address of ICM20948 on the I2C bus
//            ak09916_i2c_addr -- Address of AK09916 on the I2C bus
//            i2c_aux_master -- Use ICM20948 as auxiliary i2c bus master
//                              as opposed to i2c pass-through.
//            aux_auto_sample -- Autosample the aux i2c bus
//                               as opposed to manual sample.
//                               (only valid when i2c_aux_master is true)
//
// Returns: success -- 0
//          failure -- 2 - ICM20948 was not found
//                     3 - AK09916  was not found
//
// Initialize the ICM20948 for operation.  Must be called before anything
// useful can happen.  The main routine should initialize the I2C bus before
// calling this routine.
//

int ICM20948::init(i2c_inst_t *i2c,
                  uint8_t icm20948_i2c_addr, uint8_t ak09916_i2c_addr,
                  bool i2c_aux_master, bool aux_auto_sample) {
    sleep_ms(100);

    i2c_ = i2c;
    spi_ = nullptr;

    icm20948_i2c_addr_ = icm20948_i2c_addr;
    ak09916_i2c_addr_ = ak09916_i2c_addr;
    bypass_ = !i2c_aux_master;
    if (bypass_) {
        aux_auto_sample_ = false;
    } else {
        aux_auto_sample_ = aux_auto_sample;
    }

    return common_init();
}

//
// ICM20948::init
//
// Arguments: spi -- pointer to SPI object used to access the SPI bus
//            icm20948_spi_csn -- GPIO used as the chip select for the ICM20948
//            ak09916_i2c_addr -- Address of AK09916 on the I2C bus
//            aux_auto_sample -- Autosample the aux i2c bus
//                               as opposed to manual sample.
//
// Returns: success -- 0
//          failure -- 2 - ICM20948 was not found
//                     3 - AK09916  was not found
//
// Initialize the ICM20948 for operation.  Must be called before anything
// useful can happen.  The main routine should initialize the SPI bus before
// calling this routine.
//

int ICM20948::init(spi_inst_t *spi,
                  uint icm20948_spi_csn, uint8_t ak09916_i2c_addr,
                  bool aux_auto_sample) {
    sleep_ms(100);

    spi_ = spi;
    i2c_ = nullptr;

    icm20948_spi_csn_ = icm20948_spi_csn;
    bypass_ = false;
    aux_auto_sample_ = aux_auto_sample;

    return common_init();
}

//
// ICM20948::common_init
//
// Arguments: None
//
// Returns: success -- 0
//          failure -- 2 - ICM20948 was not found
//                     3 - AK09916  was not found
//
// Core initialize items used by both SPI and I2C init methods.
//

int ICM20948::common_init() {
    // reset the ICM20948
    icm20948_write(ICM20948_PWR_MGMT_1, 0x80);
    sleep_ms(100);
    while (icm20948_read(ICM20948_PWR_MGMT_1) & 0x80) {
        sleep_ms(1);
    }

    if (spi_) {
        set_i2c_disable(true);
    }

    if (icm20948_read(ICM20948_WHO_AM_I) != ICM20948_DEVICE_ID) {
        return 2;
    }

    // bring the chip out of sleep and set the clock to best choice
    icm20948_write(ICM20948_PWR_MGMT_1, 0x01);
    sleep_ms(50);

    // Set up access to the AK09916
    set_i2c_bypass(bypass_);

    // verify that the AK09916 is present
    if (ak09916_read(AK09916_WIA2) != AK09916_DEVICE_ID) {
        return 3;
    }

    // reset the AK09916
    ak09916_write(AK09916_CNTL3, 0x1);
    while (ak09916_read(AK09916_CNTL3) & 0x1) {
        sleep_ms(1);
    }

    // Finish setting up magnetometer
    set_mag_mode(AK09916_MODE_100HZ);
    sleep_ms(100);

    // Set up ICM20948 I2C master
    if (!bypass_ && aux_auto_sample_) {
        config_i2c_slave_sample();
    }

    return 0;
}

//
//
// ICM20948::set_i2c_bypass
//
// Arguments: bypass -- true to enable bypass or false to disable
//
// Returns: Nothing
//
// Enable or disable the I2C bypass on the ICM20948.  When bypass is enabled
// the auxiliary I2C pins of the ICM20948 are electrically connected to the
// primary I2C pins and the AK09916 becomes visible from the primary I2C bus.
//

void ICM20948::set_i2c_bypass(bool bypass) {
    bypass_ = bypass;

    // set or clear bypass
    uint8_t u = icm20948_read(ICM20948_INT_PIN_CFG);
    u = (u & ~(1 << 1)) | (bypass << 1);
    icm20948_write(ICM20948_INT_PIN_CFG, u);

    // enable or disable secondary I2C master
    u = icm20948_read(ICM20948_USER_CTRL);
    u = (u & ~(1 << 5)) | (!bypass << 5);
    icm20948_write(ICM20948_USER_CTRL, u);

    // program secondary I2C bus if it is enabled
    if (!bypass) {
#if 0
        // reset the secondary I2C master
        u = icm20948_read(ICM20948_USER_CTRL);
        u |= 0x2;
        icm20948_write(ICM20948_USER_CTRL, u);
        do {
            u = icm20948_read(ICM20948_USER_CTRL);
        } while (u & 0x2);
#endif

        // set I2C master clock to 345.6kHz
        u = icm20948_read(ICM20948_I2C_MST_CTRL);
        u &= ~0xf;
        u |= 0x7;
        icm20948_write(ICM20948_I2C_MST_CTRL, u);
    }
}

//
//
// ICM20948::set_i2c_disable
//
// Arguments: disable -- Disable or enable the primary I2C interface
//
// Returns: Nothing
//
// Enable or disable the primary I2C interface on the ICM20948.
//

void ICM20948::set_i2c_disable(bool disable) {
    uint8_t u = icm20948_read(ICM20948_USER_CTRL);
    u &= ~(1 << 4);
    u |= (disable << 4);
    icm20948_write(ICM20948_USER_CTRL, u);
}

//
// ICM20948::config_i2c_slave_sample
//
// Arguments: None
//
// Returns: Nothing
//
// Configure and start slave I2C sampling of the AK09916
//

void ICM20948::config_i2c_slave_sample(void) {
    uint8_t u;

    // disable sampling
    icm20948_write(ICM20948_I2C_SLV0_CTRL, 0x00);

    // decrease sample rate to something faster than the mag sensor update
    // rate (100Hz max) but not obnoxiously fast.  Only valid if DLPF is active
    icm20948_gyro_bandwidth_t bw = get_gyro_filter_bandwidth();
    if (bw != ICM20948_GYRO_BAND_12316_HZ) {
        icm20948_write(ICM20948_I2C_MST_DELAY_CTRL, 1);
        u = icm20948_read(ICM20948_I2C_SLV4_CTRL);
        u &= ~0x1f;
        u |= 0x5;
        icm20948_write(ICM20948_I2C_SLV4_CTRL, u);
    }

    // set up device address, register address
    icm20948_write(ICM20948_I2C_SLV0_ADDR, 0x80 | ak09916_i2c_addr_);
    icm20948_write(ICM20948_I2C_SLV0_REG, AK09916_ST1);

    // set size of read and enable sampling
    icm20948_write(ICM20948_I2C_SLV0_CTRL, 0x89);
}

//
// ICM20948::get_clock
//
// Arguments: None
//
// Returns: The clock setting
//
// Get the currently programmed clock source as one of the enumerated values
// of type icm20948_clock_select_t
//

icm20948_clock_select_t ICM20948::get_clock(void) {
    uint8_t pwr_mgmt = icm20948_read(ICM20948_PWR_MGMT_1);
    switch (pwr_mgmt & 0x7) {
    case 0:
    case 6:
        return ICM20948_INTERNAL_20MHZ;
    case 7:
        return ICM20948_STOP;
    default:
        return ICM20948_PLL;
    }
}

//
// ICM20948::set_clock
//
// Arguments: new_clock -- New clock source
//
// Returns: Nothing
//
// Program the clock source for the sensors.  The new clock should be
// one of the enumerated values of type icm20948_clock_select_t.
//

void ICM20948::set_clock(icm20948_clock_select_t new_clock) {
    uint8_t pwr_mgmt = icm20948_read(ICM20948_PWR_MGMT_1);
    pwr_mgmt &= ~0x7;
    pwr_mgmt |= new_clock & 0x7;
    icm20948_write(ICM20948_PWR_MGMT_1, pwr_mgmt);
}

//
// ICM20948::get_accel_range
//
// Arguments: None
//
// Returns: The accelerometer range
//
// Get the currently programmed accelerometer range as one of the
// enumerated values of type icm20948_accel_range_t
//

icm20948_accel_range_t ICM20948::get_accel_range(void) {
    uint8_t accel_config = icm20948_read(ICM20948_ACCEL_CONFIG);
    uint8_t accel_range = (accel_config >> 1) & 0x3;

    return (icm20948_accel_range_t)accel_range;
}

//
// ICM20948::set_accel_range
//
// Arguments: new_range -- new range to which the ICM20948 should be programmed
//
// Returns: Nothing
//
// Program the ICM20948 to the user specified range.  The range should be
// one of the enumberated values of type icm20948_accel_range_t
//

void ICM20948::set_accel_range(icm20948_accel_range_t new_range) {
    uint8_t accel_config = icm20948_read(ICM20948_ACCEL_CONFIG);
    accel_config &= ~(0x3 << 1);
    accel_config |= (uint8_t)new_range << 1;

    icm20948_write(ICM20948_ACCEL_CONFIG, accel_config);
}

//
// ICM20948::get_gyro_range
//
// Arguments: None
//
// Returns: The gyro range
//
// Get the currently programmed gyro range as one of the
// enumerated values of type icm20948_gyro_range_t
//

icm20948_gyro_range_t ICM20948::get_gyro_range(void) {
    uint8_t gyro_config = icm20948_read(ICM20948_GYRO_CONFIG_1);
    uint8_t gyro_range = (gyro_config >> 1) & 0x3;

    return (icm20948_gyro_range_t)gyro_range;
}

//
//
// ICM20948::set_gyro_range
//
// Arguments: new_range -- new range to which the ICM20948 should be programmed
//
// Returns: Nothing
//
// Program the ICM20948 to the user specified range.  The range should be
// one of the enumerated values of type icm20948_gyro_range_t
//

void ICM20948::set_gyro_range(icm20948_gyro_range_t new_range) {
    uint8_t gyro_config = icm20948_read(ICM20948_GYRO_CONFIG_1);
    gyro_config &= ~(0x3 << 1);
    gyro_config |= (uint8_t)new_range << 1;

    icm20948_write(ICM20948_GYRO_CONFIG_1, gyro_config);
}

//
// ICM20948::get_accel_filter_bandwidth
//
// Arguments: None
//
// Returns: The accelerometer bandwidth setting
//
// Get the current accelerometer filter bandwidth as one of the enumerated
// values of type icm20948_accel_bandwidth_t
//

icm20948_accel_bandwidth_t ICM20948::get_accel_filter_bandwidth(void) {
    uint8_t u = icm20948_read(ICM20948_ACCEL_CONFIG);
    uint8_t f_choice = u & 1;
    uint8_t dlpfcfg = (u >> 3) & 0x7;
    if (!f_choice) {
        return ICM20948_ACCEL_BAND_1248_HZ;
    } else {
        return (icm20948_accel_bandwidth_t)((f_choice << 3) | dlpfcfg);
    }
}

//
// ICM20948::set_accel_filter_bandwidth
//
// Arguments: bandwidth - new bandwidth for the accelerometer
//
// Returns: Nothing
//
// Program the accelerometer filter bandwidth as one of the enumerated values
// of type icm20948_accel_bandwidth_t
//

void ICM20948::set_accel_filter_bandwidth(icm20948_accel_bandwidth_t bandwidth) {
    uint8_t u = icm20948_read(ICM20948_ACCEL_CONFIG);
    u &= ~((0x7 << 3) | 1);
    if (bandwidth != ICM20948_ACCEL_BAND_1248_HZ) {
        u |= (bandwidth << 3) | 1;
    }
    icm20948_write(ICM20948_ACCEL_CONFIG, u);
}

//
// ICM20948::get_gyro_filter_bandwidth
//
// Arguments: None
//
// Returns: The gyro bandwidth setting
//
// Get the current gyro filter bandwidth as one of the enumerated values
// of type icm20948_gyro_bandwidth_t
//

icm20948_gyro_bandwidth_t ICM20948::get_gyro_filter_bandwidth(void) {
    uint8_t u = icm20948_read(ICM20948_GYRO_CONFIG_1);
    uint8_t f_choice = u & 1;
    uint8_t dlpfcfg = (u >> 3) & 0x7;
    if (!f_choice) {
        return ICM20948_GYRO_BAND_12316_HZ;
    } else {
        return (icm20948_gyro_bandwidth_t)((f_choice << 3) | dlpfcfg);
    }
}

//
// ICM20948::set_gyro_filter_bandwidth
//
// Arguments: bandwidth - new bandwidth for the gyro
//
// Returns: Nothing
//
// Program the gyro filter bandwidth as one of the enumerated values
// of type icm20948_gyro_bandwidth_t
//

void ICM20948::set_gyro_filter_bandwidth(icm20948_gyro_bandwidth_t bandwidth) {
    uint8_t u = icm20948_read(ICM20948_GYRO_CONFIG_1);
    u &= ~((0x7 << 3) | 1);
    if (bandwidth != ICM20948_GYRO_BAND_12316_HZ) {
        u |= (bandwidth << 3) | 1;
    }
    icm20948_write(ICM20948_GYRO_CONFIG_1, u);

    if (!bypass_ && aux_auto_sample_) {
        config_i2c_slave_sample();
    }
}

//
// ICM20948::get_mag_mode
//
// Arguments: None
//
// Returns: The mag mode
//
// Get the currently programmed mode of the AK09916 magnetometer as one
// of the enumerated values of type ak09916_mag_mode_t
//

ak09916_mag_mode_t ICM20948::get_mag_mode(void) {
    switch (ak09916_read(AK09916_CNTL2) & 0x1f) {
        case 0x00:
            return AK09916_MODE_POWER_DOWN;
        case 0x01:
            return AK09916_MODE_SINGLE;
        case 0x02:
            return AK09916_MODE_10HZ;
        case 0x04:
            return AK09916_MODE_10HZ;
        case 0x06:
            return AK09916_MODE_10HZ;
        case 0x08:
            return AK09916_MODE_10HZ;
        case 0x10:
            return AK09916_MODE_10HZ;
        default:
            return AK09916_MODE_POWER_DOWN;
    }
}

//
// ICM20948::set_mag_mode
//
// Arguments: new_mode -- New mode for the magnetometer
//
// Returns: Nothing
//
// Program the mode of the AK09916 magnetometer.  The mode should be one of the
// enumerated values of type ak09916_mag_mode_t.
//

void ICM20948::set_mag_mode(ak09916_mag_mode_t new_mode) {
    uint8_t mag_mode = ak09916_read(AK09916_CNTL2);
    mag_mode &= ~0x1f;
    ak09916_write(AK09916_CNTL2, mag_mode | (uint8_t)AK09916_MODE_POWER_DOWN);
    sleep_ms(10);

    switch (new_mode) {
        case AK09916_MODE_SINGLE:
            mag_mode |= (uint8_t)AK09916_MODE_SINGLE;
            break;
        case AK09916_MODE_10HZ:
            mag_mode |= (uint8_t)AK09916_MODE_10HZ;
            break;
        case AK09916_MODE_20HZ:
            mag_mode |= (uint8_t)AK09916_MODE_20HZ;
            break;
        case AK09916_MODE_50HZ:
            mag_mode |= (uint8_t)AK09916_MODE_50HZ;
            break;
        case AK09916_MODE_100HZ:
            mag_mode |= (uint8_t)AK09916_MODE_100HZ;
            break;
        case AK09916_MODE_SELF_TEST:
            mag_mode |= (uint8_t)AK09916_MODE_SELF_TEST;
            break;
        default:
            mag_mode |= (uint8_t)AK09916_MODE_POWER_DOWN;
            break;
    }
    ak09916_write(AK09916_CNTL2, mag_mode);
    sleep_ms(10);
}

//
// ICM20948::read
//
// Arguments: accel -- User allocated structure to hold the latest values
//                     of X, Y, and Z from the accelerometer
//            gyro -- User allocated structure to hold the latest values
//                    of X, Y, and Z from the gyro
//            mag -- User allocated structure to hold the latest values
//                   of X, Y, and Z from the magnetometer
//            temperature -- pointer to location to hold the latest temperature
//                           reading
//
// Returns: true -- new data was available
//          false -- no new data available
//
// Read the latest sensor data from the ICM20948 and write it to the user
// provided structures.  Any structure pointer which is NULL will be ignored.
//

bool ICM20948::read(tuple<float> *accel, tuple<float> *gyro, tuple<float> *mag,
                  float *temperature) {
    uint8_t buffer[14];
    bool    new_data = false;

    // get raw readings of temp, accel, and gyro if new data is available
    if (icm20948_read(ICM20948_INT_STATUS_1) & 0x1) {
        new_data = true;
        icm20948_read(ICM20948_ACCEL_XOUT_H, buffer, 14);

        int16_t rawAccX, rawAccY, rawAccZ;
        rawAccX = buffer[0] << 8 | buffer[1];
        rawAccY = buffer[2] << 8 | buffer[3];
        rawAccZ = buffer[4] << 8 | buffer[5];

        int16_t rawTemp;
        rawTemp = buffer[12] << 8 | buffer[13];

        int16_t rawGyroX, rawGyroY, rawGyroZ;
        rawGyroX = buffer[6] << 8 | buffer[7];
        rawGyroY = buffer[8] << 8 | buffer[9];
        rawGyroZ = buffer[10] << 8 | buffer[11];

        // adjust raw data for temp, accel, gyro
        temperature_ = (rawTemp / 340.0) + 36.53;

        icm20948_accel_range_t accel_range = get_accel_range();

        float accel_scale = 1;
        if (accel_range == ICM20948_RANGE_16_G) {
            accel_scale = 2048;
        }
        if (accel_range == ICM20948_RANGE_8_G) {
            accel_scale = 4096;
        }
        if (accel_range == ICM20948_RANGE_4_G) {
            accel_scale = 8192;
        }
        if (accel_range == ICM20948_RANGE_2_G) {
            accel_scale = 16384;
        }

        accel_.x = static_cast<float>(rawAccX) / accel_scale * ICM20948_G_TO_MPS2;
        accel_.y = static_cast<float>(rawAccY) / accel_scale * ICM20948_G_TO_MPS2;
        accel_.z = static_cast<float>(rawAccZ) / accel_scale * ICM20948_G_TO_MPS2;

        icm20948_gyro_range_t gyro_range = get_gyro_range();

        float gyro_scale = 1;
        if (gyro_range == ICM20948_RANGE_250_DPS) {
            gyro_scale = 131;
        }
        if (gyro_range == ICM20948_RANGE_500_DPS) {
            gyro_scale = 65.5;
        }
        if (gyro_range == ICM20948_RANGE_1000_DPS) {
            gyro_scale = 32.8;
        }
        if (gyro_range == ICM20948_RANGE_2000_DPS) {
            gyro_scale = 16.4;
        }

        gyro_.x = static_cast<float>(rawGyroX) / gyro_scale * ICM20948_DPS_TO_RPS;
        gyro_.y = static_cast<float>(rawGyroY) / gyro_scale * ICM20948_DPS_TO_RPS;
        gyro_.z = static_cast<float>(rawGyroZ) / gyro_scale * ICM20948_DPS_TO_RPS;
    }

    // Read mag sensor
    if (bypass_ || !aux_auto_sample_) {
        ak09916_read(AK09916_ST1, buffer, 9);
    } else {
        icm20948_read(ICM20948_EXT_SLV_SENS_DATA_00, buffer, 9);
    }

    uint8_t st1 = buffer[0];
    uint8_t st2 = buffer[8];
    uint8_t *data = &buffer[1];

    if (st1 & 0x1) {
        new_data = true;

        // ignore new data if there was overflow
        if (!(st2 & 0x8)) {
            int16_t rawMagX, rawMagY, rawMagZ;
            rawMagX = data[1] << 8 | data[0];
            rawMagY = data[3] << 8 | data[2];
            rawMagZ = data[5] << 8 | data[4];

            float mag_scale = 0.15;

            // The magnetometer in the ICM20948 is not aligned the same way as
            // the accelerometer and gyro.  The y and z axes need to be
            // reversed to have a matching coordinate system.
            mag_.x = rawMagX * mag_scale;
            mag_.y = -(rawMagY * mag_scale);
            mag_.z = -(rawMagZ * mag_scale);
        }
    }

    if (accel) {
        *accel = accel_;
    }
    if (gyro) {
        *gyro = gyro_;
    }
    if (mag) {
        *mag = mag_;
    }
    if (temperature) {
        *temperature = temperature_;
    }

    return new_data;
}

//
// ICM20948::icm20948_read
//
// Arguments: reg_addr -- Address of ICM20948 register to read
//
// Returns: success - value of register
//          failure - 0 (may conflict with valid register value)
//
// Function to read a register from the ICM20948.  The value of the
// register is returned with no reliable way to return an error.  Use the
// version of this function with user buffer and buffer size if error checking
// is desired.
//

uint8_t ICM20948::icm20948_read(uint reg_addr) {
    uint8_t data;

    icm20948_read(reg_addr, &data, 1);

    return data;
}

//
// ICM20948::icm20948_read
//
// Arguments: reg_addr -- Address of ICM20948 register to read
//            buffer -- User provided buffer for result of the read
//            len -- Number of bytes to read
//
// Returns: success -- true
//          failure -- false
//
// Function to read a register from the ICM20948 using I2C.  The value of the
// register is written to the user provided buffer which must be capable of
// holding at least "len" bytes.  On success true is returned and any error
// will result in false being returned.
//

bool ICM20948::icm20948_read(uint reg_addr, uint8_t *buffer, size_t len) {
    uint8_t bank = (reg_addr >> 8) & 0xf;
    if (bank != bank_) {
        bank <<= 4;
        if (i2c_) {
            i2c_write(i2c_, icm20948_i2c_addr_, ICM20948_REG_BANK_SEL_0, &bank, 1);
        } else {
            spi_write(spi_, icm20948_spi_csn_,
                      ICM20948_REG_BANK_SEL_0, &bank, 1);
        }
        bank_ = bank;
    }
    if (i2c_) {
        return i2c_read(i2c_, icm20948_i2c_addr_, reg_addr & 0xff, buffer, len);
    } else {
        return spi_read(spi_, icm20948_spi_csn_, reg_addr & 0xff, buffer, len);
    }
}

//
// ICM20948::ak09916_read
//
// Arguments: reg_addr -- Address of AK09916 register to read
//
// Returns: success - value of register
//          failure - 0 (may conflict with valid register value)
//
// Function to read a register from the AK09916 magnetometer within the ICM20948.
// The value of the register is returned with no reliable way to return an
// error.  Use the version of this function with user buffer and buffer size
// if error checking is desired.
//

uint8_t ICM20948::ak09916_read(uint8_t reg_addr) {
    uint8_t data;

    ak09916_read(reg_addr, &data, 1);

    return data;
}

//
// ICM20948::ak09916_read
//
// Arguments: reg_addr -- Address of AK09916 register to read
//            buffer -- User provided buffer for result of the read
//            len -- Number of bytes to read
//
// Returns: success -- true
//          failure -- false
//
// Function to read a register from the AK09916 magnetometer within the ICM20948.
// The value of the register is written to the user provided buffer which must
// be capable of holding at least "len" bytes.  On success true is returned and
// any error will result in false being returned.
//

bool ICM20948::ak09916_read(uint8_t reg_addr, uint8_t *buffer, size_t len) {
    if (bypass_) {
        return i2c_read(i2c_, ak09916_i2c_addr_, reg_addr, buffer, len);
    } else {
        for (int i = 0; i < len; i++) {
            // set up AK09916 address and r/w# bit
            icm20948_write(ICM20948_I2C_SLV4_ADDR,
                           (1 << 7) | ak09916_i2c_addr_);

            // set up the AK09916 register
            icm20948_write(ICM20948_I2C_SLV4_REG, reg_addr + i);

            // Start operation
            uint8_t u = icm20948_read(ICM20948_I2C_SLV4_CTRL);
            u |= 0x80;
            icm20948_write(ICM20948_I2C_SLV4_CTRL, u);

            // wait for completion or error
            do {
                u = icm20948_read(ICM20948_I2C_MST_STATUS);
            } while (!(u & (0x7 << 4)));

            // check for error
            if (u & (0x3 << 4)) {
                return false;
            }

            // extract result
            buffer[i] = icm20948_read(ICM20948_I2C_SLV4_DI);
        }
        return true;
    }
}

//
// ICM20948::icm20948_write
//
// Arguments: reg_addr -- Address of ICM20948 register to write
//
// Returns: Nothing
//
// Function to write a register in the ICM20948.  No value is returned.
// Use the version of this function with user buffer and buffer size
// if error checking is desired.
//

void ICM20948::icm20948_write(uint reg_addr, uint8_t data) {
    icm20948_write(reg_addr, &data, 1);
}

//
// ICM20948::icm20948_write
//
// Arguments: reg_addr -- Address of ICM20948 register to write
//            buffer -- User provided buffer with data to write to the register
//            len -- Number of bytes to write
//
// Returns: success -- true
//          failure -- false
//
// Function to write a register in the ICM20948.  The value written to the
// register is taken from the user provided buffer of size "len".  On
// success true is returned and any error will result in false being returned.
//

bool ICM20948::icm20948_write(uint reg_addr, const uint8_t *buffer,
                              size_t len) {
    uint8_t bank = (reg_addr >> 8) & 0xf;
    if (bank != bank_) {
        bank <<= 4;
        if (i2c_) {
            i2c_write(i2c_, icm20948_i2c_addr_,
                      ICM20948_REG_BANK_SEL_0, &bank, 1);
        } else {
            spi_write(spi_, icm20948_spi_csn_,
                      ICM20948_REG_BANK_SEL_0, &bank, 1);
        }
        bank_ = bank;
    }
    if (i2c_) {
        return i2c_write(i2c_, icm20948_i2c_addr_, reg_addr & 0xff, buffer, len);
    } else {
        return spi_write(spi_, icm20948_spi_csn_, reg_addr & 0xff, buffer, len);
    }
}

//
// ICM20948::ak09916_write
//
// Arguments: reg_addr -- Address of AK09916 register to write
//
// Returns: Nothing
//
// Function to write a register in the AK09916 magnetometer in the ICM20948.
// No value is returned.  Use the version of this function with user buffer and
// buffer size if error checking is desired.
//

void ICM20948::ak09916_write(uint8_t reg_addr, uint8_t data) {
    ak09916_write(reg_addr, &data, 1);
}

//
// ICM20948::ak09916_write
//
// Arguments: reg_addr -- Address of AK09916 register to write
//            buffer -- User provided buffer with data to write to the register
//            len -- Number of bytes to write
//
// Returns: success -- true
//          failure -- false
//
// Function to write a register in the AK09916 magnetometer in the ICM20948
// The value written to the register is taken from the user provided
// buffer of size "len".  On success true is returned and any error will
// result in false being returned.
//

bool ICM20948::ak09916_write(uint8_t reg_addr, const uint8_t *buffer,
                           size_t len) {
    if (bypass_) {
        return i2c_write(i2c_, ak09916_i2c_addr_, reg_addr, buffer, len);
    } else {
        for (int i = 0; i < len; i++) {
            // set up AK09916 address and r/w# bit
            icm20948_write(ICM20948_I2C_SLV4_ADDR, ak09916_i2c_addr_);

            // set up the AK09916 register
            icm20948_write(ICM20948_I2C_SLV4_REG, reg_addr + i);

            // write data
            icm20948_write(ICM20948_I2C_SLV4_DO, buffer[i]);

            // Start operation
            uint8_t u = icm20948_read(ICM20948_I2C_SLV4_CTRL);
            u |= 0x80;
            icm20948_write(ICM20948_I2C_SLV4_CTRL, u);

            // wait for completion or error
            do {
                u = icm20948_read(ICM20948_I2C_MST_STATUS);
            } while (!(u & (0x7 << 4)));

            // check for error
            if (u & (0x3 << 4)) {
                return false;
            }
        }
    }

    return true;
}

//
// ICM20948::i2c_read
//
// Arguments: i2c -- i2c object controlling the I2C bus
//            device_addr -- Address of the device on the I2C bus
//            reg_addr -- Address of register to read
//            buffer -- User provided buffer for result of the read
//            len -- Number of bytes to read
//
// Returns: success -- true
//          failure -- false
//
// Function to read a register on I2C.  It assumes a single byte of address
// must be written to the device with the register address and that subsequent
// reads will access the register.
//

bool ICM20948::i2c_read(i2c_inst_t *i2c, uint8_t device_addr, uint8_t reg_addr,
                       uint8_t *buffer, size_t len) {
    // write register address
    if (i2c_write_blocking(i2c, device_addr, &reg_addr, 1, true) != 1) {
        i2c_write_blocking(i2c, device_addr, &reg_addr, 0, false);
        return false;
    }

    // read data from register
    if (i2c_read_blocking(i2c, device_addr, buffer, len, false) != len) {
        return false;
    }

    return true;
}

//
// ICM20948::i2c_write
//
// Arguments: i2c -- i2c object controlling the I2C bus
//            device_addr -- Address of the device on the I2C bus
//            reg_addr -- Address of register to write
//            buffer -- Buffer of data bytes to write
//            len -- Number of bytes to write
//
// Returns: success -- true
//          failure -- false
//
// Function to write a register on I2C.  It assumes a single byte of address
// must be written to the device with the register address and that subsequent
// writes will access the register.
//

bool ICM20948::i2c_write(i2c_inst_t *i2c, uint8_t device_addr, uint8_t reg_addr,
                        const uint8_t *buffer, size_t len) {
    uint8_t i2c_data[33];

    if (len >= sizeof(i2c_data)) {
        return false;
    }

    i2c_data[0] = reg_addr;
    memcpy(&i2c_data[1], buffer, len);

    // write register address and data
    int retval = i2c_write_blocking(i2c, device_addr, i2c_data, len + 1, false);
    return retval == (len + 1);
}

//
// ICM20948::spi_read
//
// Arguments: spi -- spi object controlling the SPI bus
//            csn-- GPIO of chip select for device being read
//            reg_addr -- Address of register to read
//            buffer -- User provided buffer for result of the read
//            len -- Number of bytes to read
//
// Returns: success -- true
//          failure -- false
//
// Function to read a register on SPI.  It assumes a single byte of address
// must be written to the device with the register address and that subsequent
// reads will access the register.
//

bool ICM20948::spi_read(spi_inst_t *spi, uint csn, uint8_t reg_addr,
                       uint8_t *buffer, size_t len) {

    uint8_t spi_rx_data[33];
    uint8_t spi_tx_data[33];

    if (len >= sizeof(spi_tx_data)) {
        return false;
    }

    // Mark operation as a read and insert address in tx buffer
    spi_tx_data[0] = reg_addr | 0x80;

    // Do the operation full-duplex
    gpio_put(csn, 0);
    int retval = spi_write_read_blocking(spi, spi_tx_data,
                                         spi_rx_data, len + 1);
    gpio_put(csn, 1);
    memcpy(buffer, &spi_rx_data[1], len);
    return retval == (len + 1);
}

//
// ICM20948::spi_write
//
// Arguments: spi -- spi object controlling the SPI bus
//            csn-- GPIO of chip select for device being read
//            reg_addr -- Address of register to write
//            buffer -- Buffer of data bytes to write
//            len -- Number of bytes to write
//
// Returns: success -- true
//          failure -- false
//
// Function to srite a register on SPI.  It assumes a single byte of address
// must be written to the device with the register address and that subsequent
// writes will access the register.
//

bool ICM20948::spi_write(spi_inst_t *spi, uint csn, uint8_t reg_addr,
                        const uint8_t *buffer, size_t len) {
    uint8_t spi_tx_data[33];

    if (len >= sizeof(spi_tx_data)) {
        return false;
    }

    spi_tx_data[0] = reg_addr;
    memcpy(&spi_tx_data[1], buffer, len);

    // write register address and data
    gpio_put(csn, 0);
    int retval = spi_write_blocking(spi, spi_tx_data, len + 1);
    gpio_put(csn, 1);
    return retval == (len + 1);
}
