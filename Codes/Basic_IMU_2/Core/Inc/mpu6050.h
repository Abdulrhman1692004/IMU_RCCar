/*
 * mpu6050.h
 *
 *  Created on: Nov 12, 2025
 *      Author: eid16
 */

#ifndef INC_MPU6050_H_
#define INC_MPU6050_H_

#include <main.h> //so that we can use all the functions usable in the main files


//Functions' prototypes:
void mpu6050_init();
HAL_StatusTypeDef mpu6050_readGyro(double *gx, double *gy, double *gz);
void Calibrate_GyroIMU(int cal_num, float* RateCalibrationRoll, float* RateCalibrationPitch,  float* RateCalibrationYaw);
HAL_StatusTypeDef mpu6050_readAccelAngle(double* Accx, double* Accy, double* Accz, double* AngleRoll, double* AnglePitch, double* AngleYaw);



//device address
#define MPU6050_ADDR 0b11010000   //address shifted a bit to left, so that a R/W bit exists (0x68 << 1)
#define Device_Adress_write 0b11010001


#define LPF_CONFIG 0x1A
#define GYRO_CONFIG 0x1B
#define ACCEL_CONFIG 0x1C
//device config modes:
#define FS_GYRO_250  0b00000000
#define FS_GYRO_500  0b00001000
#define FS_GYRO_1000 0b00010000
#define FS_GYRO_2000 0b00011000

#define ACCEL_CONFIG 0x1C
//Acceormeter different configuration
#define FS_ACCO_250  0b00000000
#define FS_ACCO_500  0b00001000
#define FS_ACCO_1000 0b00010000
#define FS_ACCO_2000 0b00011000


//Readings form the IMU Accelormeter
#define Accel_x_init 0x3B
#define Accel_y_init 0x3D
#define Accel_z_init 0x3F
#define Accel_datasize 2

//Readings form the IMU Gyroscope:
#define GYRO_XOUT_H 0x43
#define GYRO_y_init 0x45
#define GYRO_z_init 0x47
#define GYRO_datasize 2



#endif /* INC_MPU6050_H_ */
