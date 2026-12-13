#include "stm32f4xx_hal.h"

TIM_HandleTypeDef htim2;
TIM_HandleTypeDef htim3;

#define START_PERIOD (5000 - 1)
#define WORK_TIME    (2000 - 1)

#define CONTROL_PIN GPIO_PIN_1

static void Error_Handler(void){
    __disable_irq();
    while(1){ }
}

static void PIN_Init(void){
    __HAL_RCC_GPIOA_CLK_ENABLE();
    HAL_GPIO_WritePin(GPIOA, CONTROL_PIN, GPIO_PIN_SET);

    GPIO_InitTypeDef gpio = {0};
    gpio.Pin = CONTROL_PIN;
    gpio.Mode = GPIO_MODE_OUTPUT_PP;
    gpio.Pull = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOA, &gpio);
}

static void TIM2_Init(void){
    __HAL_RCC_TIM2_CLK_ENABLE();

    htim2.Instance = TIM2;
    htim2.Init.Prescaler = 16000 - 1;
    htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim2.Init.Period = START_PERIOD;
    htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    if(HAL_TIM_Base_Init(&htim2) != HAL_OK) Error_Handler();

    __HAL_TIM_CLEAR_FLAG(&htim2, TIM_FLAG_UPDATE);

    HAL_NVIC_SetPriority(TIM2_IRQn, 2, 0);
    HAL_NVIC_EnableIRQ(TIM2_IRQn);
}

static void TIM3_Init(void){
    __HAL_RCC_TIM3_CLK_ENABLE();

    htim3.Instance = TIM3;
    htim3.Init.Prescaler = 16000 - 1;
    htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim3.Init.Period = WORK_TIME;
    htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    if(HAL_TIM_Base_Init(&htim3) != HAL_OK) Error_Handler();

    SET_BIT(htim3.Instance->CR1, TIM_CR1_OPM);
    __HAL_TIM_CLEAR_FLAG(&htim3, TIM_FLAG_UPDATE);

    HAL_NVIC_SetPriority(TIM3_IRQn, 1, 0);
    HAL_NVIC_EnableIRQ(TIM3_IRQn);
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim){
    if(htim->Instance == TIM2){
        HAL_GPIO_WritePin(GPIOA, CONTROL_PIN, GPIO_PIN_RESET);
        if(HAL_TIM_Base_Start_IT(&htim3) != HAL_OK) Error_Handler();
    } else if(htim->Instance == TIM3){
        if(HAL_TIM_Base_Stop_IT(&htim3) != HAL_OK) Error_Handler();
        HAL_GPIO_WritePin(GPIOA, CONTROL_PIN, GPIO_PIN_SET);
    }
}

void TIM2_IRQHandler(void){
    HAL_TIM_IRQHandler(&htim2);
}

void TIM3_IRQHandler(void){
    HAL_TIM_IRQHandler(&htim3);
}

void SysTick_Handler(void){
    HAL_IncTick();
}

int main(void){
    HAL_Init();
    PIN_Init();
    TIM2_Init();
    TIM3_Init();

    if(HAL_TIM_Base_Start_IT(&htim2) != HAL_OK) Error_Handler();

    while(1){ }
}