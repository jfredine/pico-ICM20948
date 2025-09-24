# Calibration

This is example code for use of an ICM20948 9-DoF accelerometer, gyro,
and magnetometer.  It will output data usable with the
[calibration program](https://www.pjrc.com/store/prop_shield.html) from
PJRC.  The calibration step is an important first step to create an
accurate [AHRS](../AHRS/README.md).

![motioncal.exe](images/calibration.png)

The cmake command for the example should be of the form:

    cmake -DPICO_PLATFORM=<rp2350|rp2040> \
          -DPICO_BOARD=<pico|pico_w|pico2|pico2_w> \
          -DIFC_BUS=<I2C|SPI> \
          <path to library>/pico-ICM20948/examples/calibration

As an example if compiling the program for a pico2_w where the sensor is
attached through the SPI bus and the ICM20948 library is located at
/home/jfredine/pico-ICM20948, the command would be:

    cmake -DPICO_PLATFORM=rp2350 \
          -DPICO_BOARD=pico2_w \
          -DIFC_BUS=SPI \
          /home/jfredine/pico-ICM20948/examples/AHRS
