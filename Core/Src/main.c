/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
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
#include "stdio.h"
//#include "GLCD/f5x7.h"
//#include "GLCD/f10x20.h"
//#include "GLCD/f9x14.h"
//#include "GLCD/AF12x16.h"
//#include "GLCD/AF12x16DF.h"
//#include "GLCD/AF9x11.h"
//#include "GLCD/AF9x10.h"
#include "GLCD/AF8x8.h"
#include "GLCD/bitmap.h"
#include "GLCD/KS108.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
//کاراکترهای سفارشی زیر فقط در فونت 8*8 وجود دارند
#define ant 		  0xa3
#define ant1 		  0x99
#define ant2 		  0xa4
#define ant3 		  0xa8
#define ant4 		  0xaa
#define bat 		  0xac
#define bat1 		  0xad
#define bat2 		  0xaf
#define bat3 		  0xb2
#define like 		  0x88
#define unlike 		  0x89
#define alarm 		  0x8b
#define speaker 	  0x8f
#define music 		  0x91
#define plugin 		  0x92
#define temp 		  0x93
#define hum 		  0x94
#define lock 		  0xa6
#define unlock 		  0xa7
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
char buffer[50]={0};
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
/* USER CODE BEGIN PFP */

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
  /* USER CODE BEGIN 2 */
  KS108_Init();
    KS108_Clear();

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
	  HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_1);
	  HAL_Delay(100);
	  HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_1);
	  HAL_Delay(100);
	  HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_1);
	  HAL_Delay(100);

		KS108_Clear(); //پاک کردن بافر صفحه نمایش
	    SetLetter(E_LETTER);//چپ چین کردن نوشتار
	    SetFont(AF8x8); // تنظیم فونت
		LcdFontXScale(1);//تنظیم عرض فونت
	    LcdFontYScale(1);//تنظیم ارتفاع فونت


	    sprintf(buffer,"%c%c%c",ant,ant2,ant4);//قرار دادن چند کاراکتر داخل یک آرایه
		DrawString(0/*line*/, 0/*x*/,buffer/*text*/, BLACK/*font color*/, WHITE/*back ground color*/);

		SetLine(0,3);//تنظيم مختصات بر اساس سطر
		PutChar(bat);//نمايش فقط یک کاراکتر
		SetLine(0,4);
		PutChar(bat1);
		SetLine(0,5);
		PutChar(bat2);
		SetLine(0,6);
		PutChar(alarm);
		SetLine(0,7);
		PutChar(music);
		SetLine(0,8);
		PutChar(plugin);
		SetLine(0,9);
		PutChar(temp);
		SetLine(0,10);
		PutChar(hum);
		SetLine(0,11);
		PutChar(lock);
		SetLine(0,12);
		PutChar(unlock);


		SetLetter(P_LETTER);//راستچین کردن نوشتار
		DrawString(1, 0, "بسم الله رحمن الرحيم", BLACK, WHITE);
		DrawString(2, 0, "شرکت نوین فنون کرمان ", BLACK, WHITE);
		DrawString(3, 0, "قابليت نمايش فونت فارسي", BLACK, WHITE);
		SetLetter(E_LETTER);//چپ چین کردن نوشتار
		DrawString(5, 0, "STM32CubeIDE", BLACK, WHITE);
		DrawString(6, 0, "NFJKCO.ir", BLACK, WHITE);
		DrawString(7, 0, "KS108 GLCD", BLACK, WHITE);
		KS108_Screen_Update();//رفرش صفحه نمایش
	    HAL_Delay(3000);
	    KS108_Clear();

	    SetLetter(P_LETTER);//
	    sprintf(buffer, "نوین فنون کرمان");
	    TextBox (0, 0,  GetMaxX(),   LcdFontHeight()+2 , buffer,  ALINE_CENTER | BORDER_RECT | BORDER_FILL  | BORDER_BEVEL);
	    TextBox (0, 20, GetMaxX(), 20+LcdFontHeight()+2 , buffer, ALINE_RIGHT  | BORDER_RECT | BORDER_BEVEL );
	    TextBox (0, 40, GetMaxX(), 40+LcdFontHeight()+2 , buffer, ALINE_LEFT   | BORDER_RECT );

	    KS108_Screen_Update();
	    HAL_Delay(3000);

	    KS108_Clear();

	    SetLetter(E_LETTER);//
	    sprintf(buffer, "NFJKCO.");
	    TextBox (0, 0,  GetMaxX(),   LcdFontHeight()+2 , buffer,  ALINE_CENTER  | BORDER_RECT | BORDER_FILL  | BORDER_BEVEL);
	    TextBox (0, 20, GetMaxX(), 20+LcdFontHeight()+2 , buffer, ALINE_RIGHT   | BORDER_RECT | BORDER_BEVEL );
	    TextBox (0, 40, GetMaxX(), 40+LcdFontHeight()+2 , buffer, ALINE_LEFT    | BORDER_RECT  );

	    KS108_Screen_Update();
	    HAL_Delay(3000);

	    KS108_Clear();
	    KS108_DrawBitmap( phone/*bitmap*/ , 0/*x*/ , 0/*y*/ , 128/*width*/ , 64/*height*/);//نمایش تصویر
	    KS108_Screen_Update();
	    HAL_Delay(1000);
	    KS108_Clear();
	    KS108_DrawBitmap( car , 0 , 0 , 128 , 64 );
	    KS108_Screen_Update();
	    HAL_Delay(1000);

	    KS108_InvertScreen();
	    KS108_Screen_Update();
	    HAL_Delay(1000);
	    KS108_InvertScreen();
	    KS108_Screen_Update();
	    HAL_Delay(1000);

	    KS108_Clear();

	    SetLetter(E_LETTER);
	      for(int number=0;number<=10;number++)
	      {
		          sprintf(buffer,"Show number : %d   ",number);//نحوه نمایش متغیر
		          DrawString( 0 , 0 ,buffer ,BLACK,WHITE);
		          HAL_Delay(100);
		          KS108_Screen_Update();
	      }
	      HAL_Delay(1000);


	      KS108_Clear();

	      SetCursor(0/*x*/, 0/*y*/);//تنظیم مختصات بر اساس پیکسل
	      SetFont(AF8x8);
	  	  LcdFontXScale(2);//تنظیم عرض فونت
	      LcdFontYScale(2);//تنظیم ارتفاع فونت
	      Puts("micronik.ir");
	      KS108_Screen_Update();
	      HAL_Delay(1000);

	      // scroll right
	      for (uint8_t scroll = 0; scroll < 0x0F; scroll++) {
	    	KS108_ScrollRight(1);
	        KS108_Screen_Update();
	        HAL_Delay(10);
	      }
	      HAL_Delay(1000);
	      // scroll left
	      for (uint8_t scroll = 0; scroll < 0x0F; scroll++) {
	    	KS108_ScrollLeft(1);
	        KS108_Screen_Update();
	        HAL_Delay(10);
	      }
	      HAL_Delay(1000);
	      // scroll right-up
	      for (uint8_t scroll = 0; scroll < GetMaxY()/2; scroll++) {
	    	KS108_ScrollRight(1);
	        KS108_ScrollUp(1);
	        KS108_Screen_Update();
	        HAL_Delay(10);
	      }
	      HAL_Delay(1000);
	      // scroll left-up
	      for (uint8_t scroll = 0; scroll < GetMaxY()/2; scroll++) {
	    	KS108_ScrollLeft(1);
	    	KS108_ScrollUp(1);
	        KS108_Screen_Update();
	        HAL_Delay(10);
	      }
	      HAL_Delay(1000);


    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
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

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 25;
  RCC_OscInitStruct.PLL.PLLN = 144;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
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
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOE, KS108_D2_Pin|KS108_D3_Pin|KS108_D4_Pin|KS108_D5_Pin
                          |KS108_D6_Pin|KS108_D7_Pin|KS108_RS_Pin|KS108_RW_Pin
                          |KS108_EN_Pin|KS108_CS1_Pin|KS108_CS2_Pin|KS108_RST_Pin
                          |KS108_D0_Pin|KS108_D1_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : KS108_D2_Pin KS108_D3_Pin KS108_D4_Pin KS108_D5_Pin
                           KS108_D6_Pin KS108_D7_Pin KS108_RS_Pin KS108_RW_Pin
                           KS108_EN_Pin KS108_CS1_Pin KS108_CS2_Pin KS108_RST_Pin
                           KS108_D0_Pin KS108_D1_Pin */
  GPIO_InitStruct.Pin = KS108_D2_Pin|KS108_D3_Pin|KS108_D4_Pin|KS108_D5_Pin
                          |KS108_D6_Pin|KS108_D7_Pin|KS108_RS_Pin|KS108_RW_Pin
                          |KS108_EN_Pin|KS108_CS1_Pin|KS108_CS2_Pin|KS108_RST_Pin
                          |KS108_D0_Pin|KS108_D1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  /*Configure GPIO pins : Up_Encoder_Pin Down_Encoder_Pin */
  GPIO_InitStruct.Pin = Up_Encoder_Pin|Down_Encoder_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : ON_Encoder_Pin */
  GPIO_InitStruct.Pin = ON_Encoder_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(ON_Encoder_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : LED_Pin */
  GPIO_InitStruct.Pin = LED_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LED_GPIO_Port, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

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
