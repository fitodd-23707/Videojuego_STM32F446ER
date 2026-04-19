/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : Main program body
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2024 STMicroelectronics.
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
#include "ili9341.h"
#include "bitmaps.h"
#include "font.h"
#include <string.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define MAX_BALAS_J1  5
#define MAX_BALAS_J2  5
#define PANTALLA_W    320
#define VEL_BALA      15
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
SPI_HandleTypeDef hspi1;

TIM_HandleTypeDef htim6;

UART_HandleTypeDef huart2;
DMA_HandleTypeDef hdma_usart2_rx;

/* USER CODE BEGIN PV */
//8extern const uint16_t inicio[];
extern const uint16_t fondo_cuphead[];
extern const uint16_t main_menu[];
uint8_t RxControl[1];
/* Dimensiones cuphead */
uint16_t x1 = 0;
uint16_t y1 = 180;
uint16_t x1w = 29;
uint16_t x1h = 30;

/* Dimensiones flor */
uint16_t xf = 220;
uint16_t yf = 130;
uint16_t fw = 72;
uint16_t fh = 96;
uint16_t vidaF = 1000;

uint8_t forward = 1;
uint8_t backward = 0;
uint8_t vidas = 4;
uint8_t anim = 0;
uint8_t movP = 0;
uint8_t f = 0;
uint8_t abajo = 0;
uint8_t arriba = 0;
uint8_t select = 0;
uint8_t flag_menu = 0;
uint8_t x = 0;
uint8_t choose = 0;

/* Banderas de accion */
uint8_t flagD = 1;
uint8_t flagI = 1;
uint8_t flagA = 1;
uint8_t flagW = 1;

/* Variables necesarias para balas */
typedef struct {
	int16_t x;       // posición X actual
	int16_t y;       // posición Y actual
	uint8_t activa;  // 1 = en vuelo, 0 = libre
	uint8_t dir;     // 1 = derecha, 0 = izquierda
	uint8_t frame;   // 0 o 1, alterna cada tick del TIM6
} Bala;

Bala balasJ1[MAX_BALAS_J1];
Bala balasJ2[MAX_BALAS_J2];

uint8_t shootJ1 = 0;
uint8_t shootJ2 = 0;
uint8_t dañoJ1 = 15;
uint8_t dañoSuper = 100;

uint8_t tickBala = 0;

/* Dimensiones Disparo J1 */
uint8_t xs1 = 26;
uint8_t ys1 = 195;
uint8_t sw1 = 25;
uint8_t sh1 = 6;

//Documentación de GitHub creada
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DMA_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_SPI1_Init(void);
static void MX_TIM6_Init(void);
/* USER CODE BEGIN PFP */
void DispararJ1(void);
void DispararJ2(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

// Busca una ranura libre y activa una bala nueva
void DispararJ1(void) {
	for (int i = 0; i < MAX_BALAS_J1; i++) {
		if (balasJ1[i].activa == 0) {
			balasJ1[i].x = x1 + 26;  // sale del brazo del personaje
			balasJ1[i].y = y1 + 15;  // altura del brazo
			balasJ1[i].activa = 1;
			balasJ1[i].dir = forward ? 1 : 0; // hereda dirección actual
			break; // solo activa UNA bala por disparo
		}
	}
}

void DispararJ2(void) {
	for (int i = 0; i < MAX_BALAS_J2; i++) {
		if (balasJ2[i].activa == 0) {
			// balasJ2[i].x = x2 + 26;
			// balasJ2[i].y = y2 + 15;
			balasJ2[i].activa = 1;
			balasJ2[i].dir = 1;
			break;
		}
	}
}
/* USER CODE END 0 */

/**
 * @brief  The application entry point.
 * @retval int
 */
int main(void) {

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
	MX_DMA_Init();
	MX_USART2_UART_Init();
	MX_SPI1_Init();
	MX_TIM6_Init();
	/* USER CODE BEGIN 2 */

	//HAL_TIM_Base_Start_IT(&htim6);
	LCD_Init();

	UART_Start_Receive_DMA(&huart2, (uint8_t*) RxControl, 1);

	//LCD_Bitmap(0, 0, 320, 240, fondo_cuphead); aquí va la imagen de inicio

	//HAL_Delay(3000);

	memset(balasJ1, 0, sizeof(balasJ1));
	memset(balasJ2, 0, sizeof(balasJ2));

	/* USER CODE END 2 */

	/* Infinite loop */
	/* USER CODE BEGIN WHILE */
	while (1) {

		while (select == 0) {

			if (flag_menu == 0) {
				LCD_Bitmap(0, 0, 320, 240, main_menu);
				LCD_Print("Selecciona nivel", 10, 10, 2, 0xFD42, 0x0821);
				LCD_Print("Fury Flower", 30, 50, 2, 0xFD42, 0x0821);
				LCD_Print("The Devil", 30, 100, 2, 0xFD42, 0x0821);
				LCD_Bitmap(5, 43, 25, 25, flechita);
				flag_menu = 1;
			}

			if (abajo == 1) {
				LCD_Bitmap(5, 93, 25, 25, flechita);
				FillRect(5, 43, 25, 25, 0x0821);
				abajo = 0;
				x = 93;
			}
			if (arriba == 1) {
				LCD_Bitmap(5, 43, 25, 25, flechita);
				FillRect(5, 93, 25, 25, 0x0821);
				arriba = 0;
				x = 43;
			}

			if ((choose == 1) && (x == 43)) {
				select = 1;
				choose = 0;
				flag_menu = 0;
			}

			if ((choose == 1) && (x == 93)) {
				select = 2;
				choose = 0;
				flag_menu = 0;
			}

		}

		while (select == 1) {

			if (flag_menu == 0) {
				LCD_Bitmap(0, 0, 320, 240, fondo_cuphead);
				flag_menu = 1;
			}

			if (((x1 + x1w >= (xf + 5)) && (x1 <= (xf + 5) + fw))
					&& ((y1 + x1h >= fh) && (x1h <= yf + fh))) {
				vidas--;
				y1 -= 5;
				for (int q = 0; q < 4; q++) {
					x1 -= 5;
					LCD_Sprite(x1, y1, 31, 36, cuphead_hurt, 4, q, 0, 0,
							0x5529);
					V_line(x1 - 1 + 36, y1, 36);
					V_line(x1 - 2 + 36, y1, 36);
					V_line(x1 - 3 + 36, y1, 36);
					V_line(x1 - 4 + 36, y1, 36);
					V_line(x1 - 5 + 36, y1, 36);
					HAL_Delay(130);
				}
				y1 += 5;
				if (vidas == 0) {
					select = 10;
				}
			}

			if (forward) {
				anim = (x1) % 6;
				LCD_Sprite(x1, y1, x1w, x1h, cuphead_run_shoot, 6, anim, 0, 0,
						0x5529);
				V_line(x1 - 1, 180, 30);
				V_line(x1 - 2, 180, 30);
				V_line(x1 - 3, 180, 30);
				V_line(x1 - 4, 180, 30);
				V_line(x1 - 5, 180, 30);
				V_line(x1 - 6, 180, 30);
				flagD = 1;
				movP = 0;
			}

			if (backward) {
				anim = (x1) % 6;
				LCD_Sprite(x1, y1, x1w, x1h, cuphead_run_shoot, 6, anim, 1, 0,
						0x5529);
				V_line(x1 + 1 + 28, 180, 30);
				V_line(x1 + 2 + 28, 180, 30);
				V_line(x1 + 3 + 28, 180, 30);
				V_line(x1 + 4 + 28, 180, 30);
				V_line(x1 + 5 + 28, 180, 30);
				V_line(x1 + 6 + 28, 180, 30);
				flagI = 1;
				movP = 0;
			}

			if (movP == 0) {
				f++;
				if (f >= 250)
					f = 0;
				int q = (f) % 6;
				LCD_Sprite(xf, yf, fw, fh, floral_fury, 9, q, 0, 0, 0x07df);
				HAL_Delay(10);
			}
			if (shootJ1 == 1) {
				DispararJ1();
				shootJ1 = 0;
				flagA = 1;
			}
			if (shootJ2 == 1) {
				DispararJ2();
				shootJ2 = 0;
				flagW = 1;
			}

			if (tickBala == 1) {
				tickBala = 0;

				for (int i = 0; i < MAX_BALAS_J1; i++) {
					if (balasJ1[i].activa) {

						// 1. Borra la posición ACTUAL (antes de mover)
						V_line(balasJ1[i].x, y1, 5);
						V_line(balasJ1[i].x - 1, y1 + 15, 6);
						V_line(balasJ1[i].x - 2, y1 + 15, 6);
						V_line(balasJ1[i].x - 3, y1 + 15, 6);
						V_line(balasJ1[i].x - 4, y1 + 15, 6);
						V_line(balasJ1[i].x - 5, y1 + 15, 6);
						V_line(balasJ1[i].x - 6, y1 + 15, 6);
						V_line(balasJ1[i].x - 7, y1 + 15, 6);
						V_line(balasJ1[i].x - 8, y1 + 15, 6);
						V_line(balasJ1[i].x - 9, y1 + 15, 6);
						V_line(balasJ1[i].x - 10, y1 + 15, 6);
						V_line(balasJ1[i].x - 11, y1 + 15, 6);
						V_line(balasJ1[i].x - 12, y1 + 15, 6);
						V_line(balasJ1[i].x - 13, y1 + 15, 6);
						V_line(balasJ1[i].x - 14, y1 + 15, 6);
						V_line(balasJ1[i].x - 15, y1 + 15, 6);

						// 2. Mueve la bala
						if (balasJ1[i].dir == 1)
							balasJ1[i].x += VEL_BALA;
						else
							balasJ1[i].x -= VEL_BALA;

						// 3. Fuera de pantalla → desactiva
						if (balasJ1[i].x > PANTALLA_W || balasJ1[i].x < 0) {
							balasJ1[i].activa = 0;
							continue;
						}

						// 4. Impacto al boss → desactiva y descuenta vida
						if (balasJ1[i].x + sw1 >= (xf + 15)
								&& balasJ1[i].x <= xf + fw
								&& balasJ1[i].y + sh1 >= yf
								&& balasJ1[i].y <= yf + fh) {
							BorrarSprite(balasJ1[i].x, balasJ1[i].y, sw1, sh1);
							balasJ1[i].activa = 0;
							vidaF -= dañoJ1;
							continue;
						}

						// 5. Dibuja en la nueva posición
						balasJ1[i].frame = (balasJ1[i].frame + 1) % 2;
						LCD_Sprite(balasJ1[i].x, balasJ1[i].y, sw1, sh1,
								shoot_basic, 2, balasJ1[i].frame,
								(balasJ1[i].dir == 0) ? 1 : 0, 0, 0x5529);
					}
				}

				for (int i = 0; i < MAX_BALAS_J2; i++) {
					if (balasJ2[i].activa) {
						BorrarSprite(balasJ2[i].x, balasJ2[i].y, sw1, sh1);

						if (balasJ2[i].dir == 1)
							balasJ2[i].x += VEL_BALA;
						else
							balasJ2[i].x -= VEL_BALA;

						if (balasJ2[i].x > PANTALLA_W || balasJ2[i].x < 0) {
							balasJ2[i].activa = 0;
							continue;
						}

						balasJ2[i].frame = (balasJ2[i].frame + 1) % 2;
						LCD_Sprite(balasJ2[i].x, balasJ2[i].y, sw1, sh1,
								shoot_basic, 2, balasJ2[i].frame,
								(balasJ2[i].dir == 0) ? 1 : 0, 0, 0x5529);
					}
				}
			}
		}

		while (select == 10) {

		}

		/* USER CODE END WHILE */

		/* USER CODE BEGIN 3 */
	}
	/* USER CODE END 3 */
}

/**
 * @brief System Clock Configuration
 * @retval None
 */
void SystemClock_Config(void) {
	RCC_OscInitTypeDef RCC_OscInitStruct = { 0 };
	RCC_ClkInitTypeDef RCC_ClkInitStruct = { 0 };

	/** Configure the main internal regulator output voltage
	 */
	__HAL_RCC_PWR_CLK_ENABLE();
	__HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);

	/** Initializes the RCC Oscillators according to the specified parameters
	 * in the RCC_OscInitTypeDef structure.
	 */
	RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
	RCC_OscInitStruct.HSIState = RCC_HSI_ON;
	RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
	RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
	RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
	RCC_OscInitStruct.PLL.PLLM = 16;
	RCC_OscInitStruct.PLL.PLLN = 336;
	RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
	RCC_OscInitStruct.PLL.PLLQ = 2;
	RCC_OscInitStruct.PLL.PLLR = 2;
	if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK) {
		Error_Handler();
	}

	/** Initializes the CPU, AHB and APB buses clocks
	 */
	RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
			| RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
	RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
	RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
	RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
	RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

	if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK) {
		Error_Handler();
	}
}

/**
 * @brief SPI1 Initialization Function
 * @param None
 * @retval None
 */
static void MX_SPI1_Init(void) {

	/* USER CODE BEGIN SPI1_Init 0 */

	/* USER CODE END SPI1_Init 0 */

	/* USER CODE BEGIN SPI1_Init 1 */

	/* USER CODE END SPI1_Init 1 */
	/* SPI1 parameter configuration*/
	hspi1.Instance = SPI1;
	hspi1.Init.Mode = SPI_MODE_MASTER;
	hspi1.Init.Direction = SPI_DIRECTION_2LINES;
	hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
	hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
	hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;
	hspi1.Init.NSS = SPI_NSS_SOFT;
	hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_2;
	hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
	hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
	hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
	hspi1.Init.CRCPolynomial = 10;
	if (HAL_SPI_Init(&hspi1) != HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN SPI1_Init 2 */

	/* USER CODE END SPI1_Init 2 */

}

/**
 * @brief TIM6 Initialization Function
 * @param None
 * @retval None
 */
static void MX_TIM6_Init(void) {

	/* USER CODE BEGIN TIM6_Init 0 */

	/* USER CODE END TIM6_Init 0 */

	TIM_MasterConfigTypeDef sMasterConfig = { 0 };

	/* USER CODE BEGIN TIM6_Init 1 */

	/* USER CODE END TIM6_Init 1 */
	htim6.Instance = TIM6;
	htim6.Init.Prescaler = 48000;
	htim6.Init.CounterMode = TIM_COUNTERMODE_UP;
	htim6.Init.Period = 200;
	htim6.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
	if (HAL_TIM_Base_Init(&htim6) != HAL_OK) {
		Error_Handler();
	}
	sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
	sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
	if (HAL_TIMEx_MasterConfigSynchronization(&htim6, &sMasterConfig)
			!= HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN TIM6_Init 2 */

	/* USER CODE END TIM6_Init 2 */

}

/**
 * @brief USART2 Initialization Function
 * @param None
 * @retval None
 */
static void MX_USART2_UART_Init(void) {

	/* USER CODE BEGIN USART2_Init 0 */

	/* USER CODE END USART2_Init 0 */

	/* USER CODE BEGIN USART2_Init 1 */

	/* USER CODE END USART2_Init 1 */
	huart2.Instance = USART2;
	huart2.Init.BaudRate = 115200;
	huart2.Init.WordLength = UART_WORDLENGTH_8B;
	huart2.Init.StopBits = UART_STOPBITS_1;
	huart2.Init.Parity = UART_PARITY_NONE;
	huart2.Init.Mode = UART_MODE_TX_RX;
	huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
	huart2.Init.OverSampling = UART_OVERSAMPLING_16;
	if (HAL_UART_Init(&huart2) != HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN USART2_Init 2 */

	/* USER CODE END USART2_Init 2 */

}

/**
 * Enable DMA controller clock
 */
static void MX_DMA_Init(void) {

	/* DMA controller clock enable */
	__HAL_RCC_DMA1_CLK_ENABLE();

	/* DMA interrupt init */
	/* DMA1_Stream5_IRQn interrupt configuration */
	HAL_NVIC_SetPriority(DMA1_Stream5_IRQn, 0, 0);
	HAL_NVIC_EnableIRQ(DMA1_Stream5_IRQn);

}

/**
 * @brief GPIO Initialization Function
 * @param None
 * @retval None
 */
static void MX_GPIO_Init(void) {
	GPIO_InitTypeDef GPIO_InitStruct = { 0 };
	/* USER CODE BEGIN MX_GPIO_Init_1 */
	/* USER CODE END MX_GPIO_Init_1 */

	/* GPIO Ports Clock Enable */
	__HAL_RCC_GPIOC_CLK_ENABLE();
	__HAL_RCC_GPIOH_CLK_ENABLE();
	__HAL_RCC_GPIOA_CLK_ENABLE();
	__HAL_RCC_GPIOB_CLK_ENABLE();

	/*Configure GPIO pin Output Level */
	HAL_GPIO_WritePin(GPIOC, LCD_RESET_Pin | PinPrueba_Pin, GPIO_PIN_RESET);

	/*Configure GPIO pin Output Level */
	HAL_GPIO_WritePin(LCD_DC_GPIO_Port, LCD_DC_Pin, GPIO_PIN_RESET);

	/*Configure GPIO pin Output Level */
	HAL_GPIO_WritePin(GPIOB, LCD_CS_Pin | SD_CS_Pin, GPIO_PIN_RESET);

	/*Configure GPIO pin : B1_Pin */
	GPIO_InitStruct.Pin = B1_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);

	/*Configure GPIO pin : LCD_RESET_Pin */
	GPIO_InitStruct.Pin = LCD_RESET_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_MEDIUM;
	HAL_GPIO_Init(LCD_RESET_GPIO_Port, &GPIO_InitStruct);

	/*Configure GPIO pin : LCD_DC_Pin */
	GPIO_InitStruct.Pin = LCD_DC_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_MEDIUM;
	HAL_GPIO_Init(LCD_DC_GPIO_Port, &GPIO_InitStruct);

	/*Configure GPIO pins : LCD_CS_Pin SD_CS_Pin */
	GPIO_InitStruct.Pin = LCD_CS_Pin | SD_CS_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_MEDIUM;
	HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

	/*Configure GPIO pin : PinPrueba_Pin */
	GPIO_InitStruct.Pin = PinPrueba_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(PinPrueba_GPIO_Port, &GPIO_InitStruct);

	/* USER CODE BEGIN MX_GPIO_Init_2 */
	/* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
	if ((RxControl[0] == 'D') && (flagD == 1)) {
		x1 += 5;
		forward = 1;
		backward = 0;
		flagD = 0;
		movP = 1;
		//HAL_UART_Transmit(&huart2, (uint8_t*) RxControl, sizeof(RxControl), 1000);
		//UART_Start_T
	}
	if ((RxControl[0] == 'I') && (flagI == 1)) {
		x1 -= 5;
		forward = 0;
		backward = 1;
		flagI = 0;
		movP = 1;
	}

	if ((RxControl[0] == 'A') && (flagA == 1)) {
		shootJ1 = 1;
		flagA = 0;
		movP = 1;
		HAL_TIM_Base_Start_IT(&htim6);
	}

	if ((RxControl[0] == 'W') && (flagW == 1)) {
		shootJ2 = 1;
		flagW = 0;
		movP = 1;
		HAL_TIM_Base_Start_IT(&htim6);
	}
	if (RxControl[0] == 'J') {
		abajo = 1;
	}
	if (RxControl[0] == 'U') {
		arriba = 1;
	}
	if (RxControl[0] == 'S') {
		choose = 1;
	}
	UART_Start_Receive_DMA(&huart2, (uint8_t*) RxControl, 1);
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
	if (htim == &htim6) {
		tickBala = 1;
		flagA = 1;
		flagW = 1;
		HAL_GPIO_TogglePin(PinPrueba_GPIO_Port, PinPrueba_Pin);

		/* Apagar el timer si no hay ninguna bala activa */
		uint8_t hayBala = 0;
		for (int i = 0; i < MAX_BALAS_J1; i++)
			if (balasJ1[i].activa) {
				hayBala = 1;
				break;
			}
		for (int i = 0; i < MAX_BALAS_J2; i++)
			if (balasJ2[i].activa) {
				hayBala = 1;
				break;
			}
		if (!hayBala)
			HAL_TIM_Base_Stop_IT(&htim6);
	}
}
/* USER CODE END 4 */

/**
 * @brief  This function is executed in case of error occurrence.
 * @retval None
 */
void Error_Handler(void) {
	/* USER CODE BEGIN Error_Handler_Debug */
	/* User can add his own implementation to report the HAL error return state */
	__disable_irq();
	while (1) {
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
