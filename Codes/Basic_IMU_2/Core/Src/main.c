/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include"mpu6050.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
I2C_HandleTypeDef hi2c1;

/* USER CODE BEGIN PV */
//Gyroscope measurements
      double RateRoll_B, RatePitch_B, RateYaw_B,RateRoll,RatePitch,RateYaw;
	// Gyroscope calibration variables.
	float RateCalibrationRoll = 0.0f, RateCalibrationPitch = 0.0f, RateCalibrationYaw = 0.0f;
	int RateCalibrationNumber = 2500;


//Accelrometer measurements:
	 double Accx,Accy,Accz, AngleRoll,AnglePitch,AngleYaw;
	//Due to optimization, These variables were dealt with as pointers for the PC, for they are not used for anything other than that, so we need to make them volitale
	//so that this situation is avoided
	float xCalibration = 0.0f, yCalibration = 0.0f, zCalibration = 0.0f;
	int accelCalibrationNumber = 500.0;

	  HAL_StatusTypeDef ret;
	  HAL_StatusTypeDef ret1;

//kalman filter parameters:
	  //kalamn state parameters:
	  double AngleRoll_Klmn = 0, UncertRoll_klmn = 2*2;
	  double AnglePitch_Klmn = 0, UncertPitch_klmn = 2*2;

	  //Kalman filter input parameters:
	    const double sample_time = 0.004;
	    //the input itself is to be the rate supplied from the Gyroscope

	  //process noise:
	    double Q = 25*sample_time*sample_time; //4^2 * Ts^2   //4 was changed to 5 (Due to Gyroscope being less dependable)

	  //Measurement:

	    double Measurement_noise = 0.5;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_I2C1_Init(void);
/* USER CODE BEGIN PFP */
void IMU_INITALIZE(void);
void IMUReadGyroAcco(void);
	//Kalman filter:
void kl_filter(double* state,  double input_control, double* input, double* model_uncert,double process_noise ,double* meas, double meas_uncert);

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_I2C1_Init();
  /* USER CODE BEGIN 2 */
  IMU_INITALIZE();

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
uint32_t last_time = HAL_GetTick();
 while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
	 IMUReadGyroAcco();
	 kl_filter(&AnglePitch_Klmn, sample_time, &RatePitch, &UncertPitch_klmn,Q ,&AnglePitch, Measurement_noise);
	 kl_filter(&AngleRoll_Klmn, sample_time, &RateRoll, &UncertRoll_klmn,Q ,&AngleRoll, Measurement_noise);
	 while((HAL_GetTick() - last_time) < (4)){}
	 last_time = HAL_GetTick();


  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI_DIV2;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL16;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.ClockSpeed = 100000;
  hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11, GPIO_PIN_RESET);

  /*Configure GPIO pin : PB0 */
  GPIO_InitStruct.Pin = GPIO_PIN_0;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pin : PA11 */
  GPIO_InitStruct.Pin = GPIO_PIN_11;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
void IMU_INITALIZE(void){
	  mpu6050_init();   // Initialize MPU6050
	  HAL_Delay(200); //This delay is added after the intiation and before the calibration so that the sensor is made sure to be awake
	  Calibrate_GyroIMU(RateCalibrationNumber, &RateCalibrationRoll, &RateCalibrationPitch, &RateCalibrationYaw);
}

void IMUReadGyroAcco(void){

    ret = mpu6050_readGyro(&RateRoll_B, &RatePitch_B, &RateYaw_B);
    ret1 = mpu6050_readAccelAngle(&Accx, &Accy, &Accz,&AngleRoll,&AnglePitch,&AngleYaw);

    if (ret == HAL_OK)
    {
      // Indicate successful read
      HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11, GPIO_PIN_SET);
      // You can view gyro_x, gyro_y, gyro_z in Live Expressions
      RateRoll = RateRoll_B - RateCalibrationRoll;
      RatePitch =  RatePitch_B - RateCalibrationPitch;
      RateYaw = RateYaw_B -  RateCalibrationYaw;
    }
    else if(ret != HAL_OK)
    {
      // Indicate read error
      HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11, GPIO_PIN_RESET);
      RateRoll = 0;
      RatePitch = 0; RateYaw = 0;
    }
    if (ret1 == HAL_OK){
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_SET);



    }
    else if( (ret1 != HAL_OK)){
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_RESET);

		 Accx = 0;
		 Accy = 0;
		 Accz = 0;
    	AngleRoll = 0;
    	AnglePitch = 0;
    	AngleYaw = 0;

    }
}


void kl_filter(double* state,  double input_control, double* input, double* model_uncert,double process_noise ,double* meas, double meas_uncert){
	//1.predict step:
	  *state = *state + ((*input) * (input_control));
	  *model_uncert = *model_uncert + (process_noise * input_control);
	//2.Update step
	  	  //a.fiding kalman gain:
	  	  double kalman_gain = (*model_uncert) / (*model_uncert + (meas_uncert * meas_uncert));
	  	  //b.new state update:
	  	  *state = *state + kalman_gain * (*meas - *state);
	  	  //c.new model_uncert
	  	  *model_uncert = (1.0f - kalman_gain) * (*model_uncert);

}



/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
