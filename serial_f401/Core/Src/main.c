/* USER CODE BEGIN Header */

/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define UART_RX_LEN         5U
#define UART_TX_LEN         48U
#define UART_TX_TIMEOUT_MS  100U
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

uint8_t RxData[10];
uint8_t TxData[UART_TX_LEN];
uint32_t s_rxCount;
uint32_t s_ledCount;

static const char kBootMsg[] = "UART ready: 115200 8N1, send 5 bytes\r\n";

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
static uint32_t App_AppendHex8(uint8_t *p, uint8_t v);
static uint32_t App_AppendDec(uint8_t *p, uint32_t v);
static void App_SendReply(const uint8_t *buf, uint32_t n);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

static uint32_t App_AppendHex8(uint8_t *p, uint8_t v)
{
  static const char kHex[] = "0123456789ABCDEF";

  p[0] = (uint8_t)kHex[(v >> 4) & 0x0FU];
  p[1] = (uint8_t)kHex[v & 0x0FU];
  return 2U;
}

static uint32_t App_AppendDec(uint8_t *p, uint32_t v)
{
  uint8_t tmp[10];
  uint32_t n = 0U;
  uint32_t i;

  if (v == 0U)
  {
    p[0] = (uint8_t)'0';
    return 1U;
  }

  while ((v > 0U) && (n < sizeof(tmp)))
  {
    tmp[n] = (uint8_t)('0' + (v % 10U));
    v /= 10U;
    n++;
  }

  for (i = 0U; i < n; i++)
  {
    p[i] = tmp[n - 1U - i];
  }

  return n;
}

static void App_SendReply(const uint8_t *buf, uint32_t n)
{
  (void)HAL_UART_Transmit(&huart1, (uint8_t *)buf, (uint16_t)n, UART_TX_TIMEOUT_MS);
}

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
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */

  App_SendReply((const uint8_t *)kBootMsg, (uint32_t)sizeof(kBootMsg) - 1U);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    if (HAL_UART_Receive(&huart1, RxData, UART_RX_LEN, 1000U) == HAL_OK)
    {
      uint32_t len = 0U;
      uint32_t i;

      s_rxCount++;

      if (RxData[0] == 'c')
      {
        HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13);
        s_ledCount++;
      }

      TxData[len] = 'R';
      len++;
      TxData[len] = 'X';
      len++;
      TxData[len] = ':';
      len++;

      for (i = 0U; i < UART_RX_LEN; i++)
      {
        len += App_AppendHex8(&TxData[len], RxData[i]);
        TxData[len] = ' ';
        len++;
      }

      TxData[len] = 'L';
      len++;
      TxData[len] = 'E';
      len++;
      TxData[len] = 'D';
      len++;
      TxData[len] = ':';
      len++;
      len += App_AppendDec(&TxData[len], s_ledCount);

      TxData[len] = ' ';
      len++;
      TxData[len] = 'N';
      len++;
      TxData[len] = ':';
      len++;
      len += App_AppendDec(&TxData[len], s_rxCount);

      TxData[len] = '\r';
      len++;
      TxData[len] = '\n';
      len++;

      App_SendReply(TxData, len);

      RxData[0] = 0U;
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
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE2);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 12;
  RCC_OscInitStruct.PLL.PLLN = 96;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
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

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
  {
    Error_Handler();
  }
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

  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
