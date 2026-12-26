#include "mpu6050.h"
#include "config.h"
#include <stdint.h>

void mpu6050_reset(i2c_inst_t *i2c_inst , uint8_t device_address ) {
    // Two byte reset. First byte register, second byte data
    // There are a load more options to set up the device in different ways that could be added here
    uint8_t buf[] = {0x6B, 0x80};
    // i2c_write_blocking(i2c_default, addr, buf, 2, false);
    // i2c_write_blocking(i2c0, SENS_MPU6050_ADDR, buf, 2, false);
    i2c_write_blocking(i2c_inst, device_address, buf, 2, false);
    sleep_ms(100); // Allow device to reset and stabilize

    // Clear sleep mode (0x6B register, 0x00 value)
    buf[1] = 0x00;  // Clear sleep mode by writing 0x00 to the 0x6B register
    // i2c_write_blocking(i2c_default, addr, buf, 2, false); 
    // i2c_write_blocking(i2c0, SENS_MPU6050_ADDR, buf, 2, false); 
    i2c_write_blocking(i2c_inst, device_address, buf, 2, false); 
    sleep_ms(10); // Allow stabilization after waking up
}

void mpu6050_read_raw(i2c_inst_t *i2c_inst , uint8_t device_address, int16_t accel[3], int16_t gyro[3], int16_t *temp) {
    // For this particular device, we send the device the register we want to read
    // first, then subsequently read from the device. The register is auto incrementing
    // so we don't need to keep sending the register we want, just the first.

    uint8_t buffer[6];

    // Start reading acceleration registers from register 0x3B for 6 bytes
    uint8_t val = 0x3B;
    // i2c_write_blocking(i2c_default, addr, &val, 1, true); // true to keep master control of bus
    // i2c_read_blocking(i2c_default, addr, buffer, 6, false);    
    // i2c_write_blocking(i2c0, SENS_MPU6050_ADDR, &val, 1, true); // true to keep master control of bus
    // i2c_read_blocking(i2c0, SENS_MPU6050_ADDR, buffer, 6, false);
    
    i2c_write_blocking(i2c_inst, device_address, &val, 1, true); // true to keep master control of bus
    i2c_read_blocking(i2c_inst, device_address, buffer, 6, false);

    for (int i = 0; i < 3; i++) {
        accel[i] = (buffer[i * 2] << 8 | buffer[(i * 2) + 1]);
    }

    // Now gyro data from reg 0x43 for 6 bytes
    // The register is auto incrementing on each read
    val = 0x43;
    // i2c_write_blocking(i2c_default, addr, &val, 1, true);
    // i2c_read_blocking(i2c_default, addr, buffer, 6, false);  // False - finished with bus
    // i2c_write_blocking(i2c0, SENS_MPU6050_ADDR, &val, 1, true);
    // i2c_read_blocking(i2c0, SENS_MPU6050_ADDR, buffer, 6, false);  // False - finished with bus

    i2c_write_blocking(i2c_inst, device_address, &val, 1, true);
    i2c_read_blocking(i2c_inst, device_address, buffer, 6, false);  // False - finished with bus

    for (int i = 0; i < 3; i++) {
        gyro[i] = (buffer[i * 2] << 8 | buffer[(i * 2) + 1]);;
    }

    // Now temperature from reg 0x41 for 2 bytes
    // The register is auto incrementing on each read
    val = 0x41;
    // i2c_write_blocking(i2c_default, addr, &val, 1, true);
    // i2c_read_blocking(i2c_default, addr, buffer, 2, false);  // False - finished with bus
    // i2c_write_blocking(i2c0, SENS_MPU6050_ADDR, &val, 1, true);
    // i2c_read_blocking(i2c0, SENS_MPU6050_ADDR, buffer, 2, false);  // False - finished with bus

    i2c_write_blocking(i2c_inst, device_address, &val, 1, true);
    i2c_read_blocking(i2c_inst, device_address, buffer, 2, false);  // False - finished with bus

    *temp = buffer[0] << 8 | buffer[1];
}



uint8_t mpu6050_read_register(i2c_inst_t *i2c_inst, uint8_t device_address, const uint8_t register_address){

    uint8_t buffer[1] = {0};

    i2c_write_blocking(i2c_inst, device_address, &register_address, 1, true);
    i2c_read_blocking(i2c_inst, device_address, buffer, 1, false);  // False - finished with bus

    return buffer[0];
}

void mpu6050_config_dlpf(i2c_inst_t *i2c_inst , uint8_t device_address, uint8_t config){
    const uint8_t DLPF_CONFIG_REGISTER = 0x1A;
    uint8_t buffer[1] = {0};

    // Setting bits 4 and 3 to match the enum gyro_range input
    buffer[0] &= ~(0x07);                 // clear bits 4:3
    buffer[0] |= (config & 0x07); //Shift the last 3 bits &   0x07  - 00000111

    i2c_write_blocking(i2c_inst, device_address, &DLPF_CONFIG_REGISTER, 1, true);
    i2c_read_blocking(i2c_inst, device_address, buffer, 1, false);  // False - finished with bus


}

void mpu6050_config_gyro(i2c_inst_t *i2c_inst , uint8_t device_address, mpu6050_gyro_range gyro_range){
    const uint8_t GYRO_CONFIG_REGISTER = 0x27;
    uint8_t buffer[1] = {0};

    // Setting bits 4 and 3 to match the enum gyro_range input
    buffer[0] &= ~(0x03 << 3);                 // clear bits 4:3
    buffer[0] |= (gyro_range << 3);
    //Set to 1000_deg_s for test
    printf("Expected Buffer of 0x10 : Calc Buffer of 0x%X" , buffer[0]);
    sleep_ms(3000);
    
    i2c_write_blocking(i2c_inst, device_address, &GYRO_CONFIG_REGISTER, 1, true);
    i2c_read_blocking(i2c_inst, device_address, buffer, 1, false);  // False - finished with bus

}


void mpu6050_read_acceleration(i2c_inst_t *i2c_inst , uint8_t device_address, int16_t accel[3]){

    uint8_t buffer[6];

    // Start reading acceleration registers from register 0x3B for 6 bytes
   // uint8_t val = 0x3B;
    const uint8_t ACCELEROMETER_REGISTER = 0x3B;

    i2c_write_blocking(i2c_inst, device_address, &ACCELEROMETER_REGISTER, 1, true); // true to keep master control of bus
    i2c_read_blocking(i2c_inst, device_address, buffer, 6, false);
    accel[0] = (int16_t)(((uint16_t)buffer[0] << 8) | buffer[1]);   //Combing the reads of the 8 bit regietrs into 1 16bit value, which is then signed
    accel[1] = (int16_t)(((uint16_t)buffer[2] << 8) | buffer[3]);   //Combing the reads of the 8 bit regietrs into 1 16bit value, which is then signed
    accel[2] = (int16_t)(((uint16_t)buffer[4] << 8) | buffer[5]);   //Combing the reads of the 8 bit regietrs into 1 16bit value, which is then signed

}

void mpu6050_read_gyro(i2c_inst_t *i2c_inst , uint8_t device_address, int16_t gyro[3]){

    uint8_t buffer[6];

    // Start reading acceleration registers from register 0x43 for 6 bytes
    const uint8_t GYROSCOPE_REGISTER = 0x43;

    i2c_write_blocking(i2c_inst, device_address, &GYROSCOPE_REGISTER, 1, true); // true to keep master control of bus
    i2c_read_blocking(i2c_inst, device_address, buffer, 6, false);
    gyro[0] = (int16_t)(((uint16_t)buffer[0] << 8) | buffer[1]);   //Combing the reads of the 8 bit regietrs into 1 16bit value, which is then signed
    gyro[1] = (int16_t)(((uint16_t)buffer[2] << 8) | buffer[3]);   //Combing the reads of the 8 bit regietrs into 1 16bit value, which is then signed
    gyro[2] = (int16_t)(((uint16_t)buffer[4] << 8) | buffer[5]);   //Combing the reads of the 8 bit regietrs into 1 16bit value, which is then signed
}








