#include "mpu6050.h"
#include <math.h>

extern I2C_HandleTypeDef hi2c1;
extern double RateRoll_B, RatePitch_B, RateYaw_B;
extern 	double Accx,Accy,Accz, AngleRoll,AnglePitch,AngleYaw;

//The definitions of RateRoll,Pitch,Yaw calibration are removed cuz no need for their defintion here, and it casued trobule in the three definitoins making them read sometimes strangely



void mpu6050_init(void)
{
    uint8_t check;
    uint8_t data;

    // Read WHO_AM_I register
    HAL_I2C_Mem_Read(&hi2c1, MPU6050_ADDR, 0x75, 1, &check, 1, 100);

    if (check == 104)  // 0x68: Checks if an address is 0x68
    {
        // Power management register 0x6B -> wake up MPU6050
        data = 0;
        HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR, 0x6B, 1, &data, 1, 100); //(handler,Main_Address,Sub_address,MemAdressSize,data,datasize,TimeOut

        //Applying a Low-pass filter at 10Hz
        data = 0x05;
        HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR, LPF_CONFIG, 1, &data, 1, 100); //(handler,Main_Address,Sub_address,MemAdressSize,data,datasize,TimeOut



        // Set Gyro full-scale range = ±500°/s. This means that all values got from the gyroscope readings should be divided by 65.5. (See pg31 in documnetation)
        data = 0x08;
        HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR, GYRO_CONFIG, 1, &data, 1, 100); //(handler,Main_Address,Sub_address,MemAdressSize,data,datasize,TimeOut)


        // Set Accelormeter full-scale range = 8g.| So each value produced from the readings of teh accelrometer is divided by 4096.0
        //Important note from ESP32 project: Divide the floats by 4096.0 not 4096, so that value produced is a float not an integer
        data = 0x10;
        HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR, ACCEL_CONFIG, 1, &data, 1, 100); //(handler,Main_Address,Sub_address,MemAdressSize,data,datasize,TimeOut)




    }
}

HAL_StatusTypeDef mpu6050_readGyro(double *gx, double *gy, double *gz)
{
    HAL_StatusTypeDef ret;
    uint8_t buffer[6];


    ret = HAL_I2C_Mem_Read(&hi2c1, MPU6050_ADDR, GYRO_XOUT_H, 1, buffer, 6, 100);
    if (ret != HAL_OK) return ret;

    *gx = ((int16_t)(buffer[0] << 8 | buffer[1]) /65.5);
    *gy = ((int16_t)(buffer[2] << 8 | buffer[3]) / 65.5);
    *gz = ((int16_t)(buffer[4] << 8 | buffer[5]) / 65.5);

    //these need to be divided by 65.5, in order to fullifl the accuracy set before
    return HAL_OK;
}

void Calibrate_GyroIMU(int cal_num, float* RateCalibrationRoll, float* RateCalibrationPitch,  float* RateCalibrationYaw){
	  *RateCalibrationRoll = 0;
	  *RateCalibrationPitch = 0;
	  *RateCalibrationYaw = 0;

	  for (int RateCalibrationNumber = 0; RateCalibrationNumber < cal_num; RateCalibrationNumber++) {
		     mpu6050_readGyro(&RateRoll_B,&RatePitch_B,&RateYaw_B);
			*RateCalibrationRoll  += RateRoll_B;
			*RateCalibrationPitch += RatePitch_B;
			*RateCalibrationYaw   += RateYaw_B;
			HAL_Delay(1);
	  }
	  *RateCalibrationRoll  /= cal_num;
	  *RateCalibrationPitch /= cal_num;
	  *RateCalibrationYaw   /= cal_num;
}

HAL_StatusTypeDef mpu6050_readAccelAngle(double* Accx, double* Accy, double* Accz, double* AngleRoll, double* AnglePitch, double* AngleYaw){
    HAL_StatusTypeDef ret;
    uint8_t buffer[6];


    ret = HAL_I2C_Mem_Read(&hi2c1, MPU6050_ADDR, Accel_x_init, 1, buffer, 6, 100);
    if (ret != HAL_OK) return ret;

    *Accx = ((int16_t)(buffer[0] << 8 | buffer[1]) /4096.0);
    *Accy = ((int16_t)(buffer[2] << 8 | buffer[3]) / 4096.0);
    *Accz = ((int16_t)(buffer[4] << 8 | buffer[5]) / 4096.0);

    float X = *Accx;
    float Y = *Accy;
    float Z = *Accz;

    // Fix 2: Correct Radian to Degree conversion (multiply by 180/PI)
    // Roll: Rotation around X-axis
    *AngleRoll = atan(Y / sqrt(X * X + Z * Z)) * (180.0 / 3.141592);

    // Pitch: Rotation around Y-axis
    *AnglePitch = -atan(X / sqrt(Y * Y + Z * Z)) * (180.0 / 3.141592);

    // Yaw cannot be calculated accurately with only an accelerometer.
    // This will usually just return 0 or noise.
    *AngleYaw = 0;


    return HAL_OK; //We needed to add this statment as the function itself is type: HAL_StatusTypeDef
    //So all the paths takable by it should return such a value


}


