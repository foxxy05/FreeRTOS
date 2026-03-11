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
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
//===============================================
//============= NATIVE FREERTOS API =============
//===============================================
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"
#include "timers.h"
#include "event_groups.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define EV_BIT_0     ( 1 << 0 )
#define EV_BIT_1     ( 1 << 1 )
#define EV_ALL_BITS  ( EV_BIT_0 | EV_BIT_1 )
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};

/* USER CODE BEGIN PV */
//===============================================
/* ============= RTOS OBJECT HANDLES ============= */
//===============================================

/* Tasks */
TaskHandle_t taskExampleHandle;
//===============================================

/* Queues */
QueueHandle_t queueExample;
QueueHandle_t queueStructExample;
//===============================================

/* Semaphores */
SemaphoreHandle_t semBinaryExample;
SemaphoreHandle_t semCountingExample;
//===============================================

/* Mutex */
SemaphoreHandle_t mutexExample;
SemaphoreHandle_t mutexRecursiveExample;
//===============================================

/* Software Timer */
TimerHandle_t timerExample;
//===============================================

/* Event Groups */
EventGroupHandle_t eventGroupExample;
//===============================================

//===============================================
/* ============= QUEUE DATA TYPES ============= */
//===============================================
/* Example structure for queue transfer */
typedef struct
{
    uint8_t id;
    float   value;
} QueueData_t;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
void StartDefaultTask(void *argument);

/* USER CODE BEGIN PFP */
static void vTaskExample   (void *pvParameters);
static void vTimerCallback (TimerHandle_t xTimer);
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

  /* USER CODE END 2 */

  /* Init scheduler */
  osKernelInitialize();

  /* USER CODE BEGIN RTOS_MUTEX */
  //===============================================
  /* ============= MUTEX CREATION ============= */
  //===============================================
  /* Mutex used to protect shared resources
     (UART, SPI, I2C, shared variables, etc.) */
  mutexExample = xSemaphoreCreateMutex();
  if (mutexExample == NULL)
  {
      Error_Handler();
  }

  mutexRecursiveExample = xSemaphoreCreateRecursiveMutex();
  if (mutexRecursiveExample == NULL)
  {
      Error_Handler();
  }
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  //===============================================
  /* ============= SEMAPHORE CREATION ============= */
  //===============================================
  /* Binary semaphore
     Used for simple task synchronization or ISR -> task signaling */
  semBinaryExample = xSemaphoreCreateBinary();

  /* Counting semaphore
     Useful when multiple events/resources must be counted */
  semCountingExample = xSemaphoreCreateCounting(
                           5,   /* maximum count */
                           0    /* initial count */
                       );

  if (semBinaryExample == NULL || semCountingExample == NULL)
  {
      Error_Handler();
  }
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  //===============================================
  /* ============= TIMER CREATION ============= */
  //===============================================
  /* pdTRUE  = auto-reload (repeating timer)     */
  /* pdFALSE = one-shot (fires once, then stops) */
  timerExample = xTimerCreate(
                     "TimerExample",      /* name (debug only)  */
                     pdMS_TO_TICKS(500),  /* period             */
                     pdTRUE,              /* auto-reload        */
                     (void *)0,           /* timer ID           */
                     vTimerCallback       /* callback function  */
                 );
  if (timerExample == NULL)
  {
      Error_Handler();
  }
  xTimerStart(timerExample, 0);
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  //===============================================
  /* ============= QUEUE CREATION ============= */
  //===============================================
  /* Queue of integers */
  queueExample = xQueueCreate(
                     10,          /* queue length */
                     sizeof(int)  /* item size    */
                 );

  /* Queue of structures */
  queueStructExample = xQueueCreate(
                           5,                  /* queue length */
                           sizeof(QueueData_t) /* item size    */
                       );

  if (queueExample == NULL || queueStructExample == NULL)
  {
      Error_Handler();
  }
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  //===============================================
  /* ============= TASK CREATION ============= */
  //===============================================
  xTaskCreate(
      vTaskExample,          /* task function              */
      "TaskExample",         /* name (debug only)          */
      256,                   /* stack in WORDS (not bytes) */
      NULL,                  /* argument passed to task    */
      tskIDLE_PRIORITY + 2,  /* priority                   */
      &taskExampleHandle     /* handle out                 */
  );
  if (taskExampleHandle == NULL)
  {
      Error_Handler();
  }
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  //===============================================
  /* ============= EVENT GROUP CREATION ============= */
  //===============================================
  eventGroupExample = xEventGroupCreate();
  if (eventGroupExample == NULL)
  {
      Error_Handler();
  }
  /* USER CODE END RTOS_EVENTS */

  /* Start scheduler */
  osKernelStart();

  /* We should never get here as control is now taken by the scheduler */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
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
  RCC_OscInitStruct.HSEState = RCC_HSE_OFF;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 7;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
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
  __HAL_RCC_GPIOD_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOD, LED1_Pin|LED2_Pin|LED3_Pin|LED4_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : LED1_Pin LED2_Pin LED3_Pin LED4_Pin */
  GPIO_InitStruct.Pin = LED1_Pin|LED2_Pin|LED3_Pin|LED4_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/* =============================================================================
 * TASK: vTaskExample
 * =============================================================================
 * Duplicate this for every new task. Rename, keep what you need, remove what
 * you don't. All major API calls are shown once here as a reference.
 * =========================================================================== */
static void vTaskExample(void *pvParameters)
{
    int          rxInt    = 0;
    QueueData_t  rxStruct = {0};
    EventBits_t  uxBits   = 0;

    for (;;)
    {
        /* -----------------------------------------------------------------
         * QUEUE — SEND (task context)
         * xQueueSendToBack  : adds to back  (same as xQueueSend)
         * xQueueSendToFront : adds to front (highest priority item)
         * ----------------------------------------------------------------- */
        int txInt = 42;
        xQueueSend(queueExample, &txInt, pdMS_TO_TICKS(10));

        QueueData_t txStruct = { .id = 1, .value = 3.14f };
        xQueueSend(queueStructExample, &txStruct, pdMS_TO_TICKS(10));

        /* -----------------------------------------------------------------
         * QUEUE — RECEIVE (task context)
         * Blocks until item arrives or timeout expires
         * ----------------------------------------------------------------- */
        if (xQueueReceive(queueExample, &rxInt, pdMS_TO_TICKS(100)) == pdTRUE)
        {
            /* use rxInt here */
        }

        if (xQueueReceive(queueStructExample, &rxStruct, pdMS_TO_TICKS(100)) == pdTRUE)
        {
            /* use rxStruct.id and rxStruct.value here */
        }

        /* -----------------------------------------------------------------
         * MUTEX — protect a shared resource
         * Never hold a mutex across a vTaskDelay
         * ----------------------------------------------------------------- */
        if (xSemaphoreTake(mutexExample, pdMS_TO_TICKS(100)) == pdTRUE)
        {
            /* access shared resource here */
            xSemaphoreGive(mutexExample);
        }

        /* -----------------------------------------------------------------
         * RECURSIVE MUTEX — same task can take multiple times
         * Must give the exact same number of times it was taken
         * ----------------------------------------------------------------- */
        if (xSemaphoreTakeRecursive(mutexRecursiveExample, pdMS_TO_TICKS(100)) == pdTRUE)
        {
            if (xSemaphoreTakeRecursive(mutexRecursiveExample, pdMS_TO_TICKS(100)) == pdTRUE)
            {
                /* nested critical section */
                xSemaphoreGiveRecursive(mutexRecursiveExample);
            }
            xSemaphoreGiveRecursive(mutexRecursiveExample);
        }

        /* -----------------------------------------------------------------
         * BINARY SEMAPHORE — block until signaled by ISR or another task
         * portMAX_DELAY = wait forever with no timeout
         * ----------------------------------------------------------------- */
        if (xSemaphoreTake(semBinaryExample, portMAX_DELAY) == pdTRUE)
        {
            /* event received — handle it here */
        }

        /* -----------------------------------------------------------------
         * COUNTING SEMAPHORE — each Take acquires one resource slot
         * Give it back when done to release the slot
         * ----------------------------------------------------------------- */
        if (xSemaphoreTake(semCountingExample, pdMS_TO_TICKS(50)) == pdTRUE)
        {
            /* one resource slot acquired */
            xSemaphoreGive(semCountingExample);
        }

        /* -----------------------------------------------------------------
         * EVENT GROUP — wait for bits set by ISR, timer, or another task
         * Arg 3 pdTRUE  = clear waited bits on exit
         * Arg 4 pdFALSE = unblock on ANY bit set (pdTRUE = ALL bits must be set)
         * ----------------------------------------------------------------- */
        uxBits = xEventGroupWaitBits(
                     eventGroupExample,
                     EV_ALL_BITS,         /* which bits to wait for */
                     pdTRUE,              /* clear on exit          */
                     pdFALSE,             /* wait for ANY bit       */
                     pdMS_TO_TICKS(200)   /* timeout                */
                 );

        if (uxBits & EV_BIT_0) { /* EV_BIT_0 fired */ }
        if (uxBits & EV_BIT_1) { /* EV_BIT_1 fired */ }

        /* -----------------------------------------------------------------
         * SOFTWARE TIMER — control from task context
         * ----------------------------------------------------------------- */
        xTimerStart(timerExample, 0);   /* start or restart    */
        xTimerStop (timerExample, 0);   /* stop                */
        xTimerReset(timerExample, 0);   /* restart period from now */

        /* -----------------------------------------------------------------
         * TASK DELAY — always use pdMS_TO_TICKS, never raw tick numbers
         * ----------------------------------------------------------------- */
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}


/* =============================================================================
 * TIMER CALLBACK: vTimerCallback
 * =============================================================================
 * Runs inside the FreeRTOS timer daemon task.
 * NEVER call blocking APIs here. Use FromISR variants only.
 * =========================================================================== */
static void vTimerCallback(TimerHandle_t xTimer)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    xSemaphoreGiveFromISR(semBinaryExample, &xHigherPriorityTaskWoken);
    xEventGroupSetBits(eventGroupExample, EV_BIT_0);

    int val = 99;
    xQueueSendFromISR(queueExample, &val, &xHigherPriorityTaskWoken);

    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}


/* =============================================================================
 * ISR PATTERN — copy into any HAL IRQ callback
 * =============================================================================
 * Always use FromISR variants. Never call regular API inside an ISR.
 * =========================================================================== */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    if (GPIO_Pin == GPIO_PIN_0)
    {
        xSemaphoreGiveFromISR(semBinaryExample, &xHigherPriorityTaskWoken);
        xEventGroupSetBitsFromISR(eventGroupExample, EV_BIT_1, &xHigherPriorityTaskWoken);

        int isrVal = 1;
        xQueueSendFromISR(queueExample, &isrVal, &xHigherPriorityTaskWoken);
    }

    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

/* USER CODE END 4 */

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN 5 */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END 5 */
}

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
