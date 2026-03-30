#include <stm32f4xx_hal.h>

typedef struct {
  GPIO_InitTypeDef led1;
  GPIO_InitTypeDef led2;
  GPIO_InitTypeDef led3;
}LED;

LED led;

void SystemClock_Config(void);
static void MX_GPIO_Init(void);
void Error_Handler(void);

void init_led(){
  led.led1.Pin = GPIO_PIN_13;         
  led.led1.Mode = GPIO_MODE_OUTPUT_PP; 

  HAL_GPIO_Init(GPIOE, &led.led1);
  HAL_GPIO_WritePin(GPIOE, GPIO_PIN_13, GPIO_PIN_SET);

  led.led2.Pin = GPIO_PIN_14;         
  led.led2.Mode = GPIO_MODE_OUTPUT_PP; 

  HAL_GPIO_Init(GPIOE, &led.led2);
  HAL_GPIO_WritePin(GPIOE, GPIO_PIN_14, GPIO_PIN_SET);

  led.led3.Pin = GPIO_PIN_15;         
  led.led3.Mode = GPIO_MODE_OUTPUT_PP; 

  HAL_GPIO_Init(GPIOE, &led.led3);
  HAL_GPIO_WritePin(GPIOE, GPIO_PIN_15, GPIO_PIN_SET);
}

void blank_led(GPIO_InitTypeDef *led, int delay){
  HAL_GPIO_TogglePin(GPIOE, led->Pin);
  HAL_Delay(300 + delay);
  HAL_GPIO_TogglePin(GPIOE, led->Pin);
  HAL_Delay(300 + delay);
}

int main(void) {
    HAL_Init();
    MX_GPIO_Init();
    init_led();
    SystemClock_Config();


    blank_led(&led.led1, 50);
    
    while (1) {
    }
}

void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

static void MX_GPIO_Init(void)
{
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOE_CLK_ENABLE();
}

void Error_Handler(void)
{
  __disable_irq();
  while (1)
  {
  }
}

// Заглушки для HAL (если нужны)
#ifdef __GNUC__
int __io_putchar(int ch) {
    // Реализация printf через UART
    return ch;
}
#endif