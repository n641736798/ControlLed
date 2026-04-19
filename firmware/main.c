#include "stm32f1xx_hal.h" 
#include <string.h> 
 
// 全局变量 
UART_HandleTypeDef huart1; 
uint8_t rx_buffer; // 用于接收单字节指令 
 
// 函数声明 
void SystemClock_Config(void); 
static void MX_GPIO_Init(void); 
static void MX_USART1_UART_Init(void); 
void LED_On(void); 
void LED_Off(void); 
 
int main(void) 
{ 
    HAL_Init(); 
    SystemClock_Config(); 
    MX_GPIO_Init(); 
    MX_USART1_UART_Init(); 
 
    // 启动串口中断接收 
    HAL_UART_Receive_IT(&huart1, &rx_buffer, 1); 
 
    while (1) 
    { 
        // 主循环空闲 
    } 
} 
 
// 串口中断接收回调函数 
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) 
{ 
    if (huart->Instance == USART1) 
    { 
        // 根据接收到的指令控制LED 
        if (rx_buffer == '1') 
        { 
            LED_On(); // 收到'1'，点亮LED 
            HAL_UART_Transmit(&huart1, (uint8_t*)"LED ON\r\n", 7, 100); 
        } 
        else if (rx_buffer == '0') 
        { 
            LED_Off(); // 收到'0'，熄灭LED 
            HAL_UART_Transmit(&huart1, (uint8_t*)"LED OFF\r\n", 8, 100); 
        } 
        // 重新使能接收中断 
        HAL_UART_Receive_IT(&huart1, &rx_buffer, 1); 
    } 
} 
 
// LED 控制函数 
void LED_On(void) 
{ 
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET); 
} 
void LED_Off(void) 
{ 
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET); 
} 
 
// 引脚初始化 
static void MX_GPIO_Init(void) 
{ 
    GPIO_InitTypeDef GPIO_InitStruct = {0}; 
    __HAL_RCC_GPIOC_CLK_ENABLE(); 
    GPIO_InitStruct.Pin = GPIO_PIN_13; 
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP; 
    GPIO_InitStruct.Pull = GPIO_NOPULL; 
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW; 
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct); 
    LED_Off(); // 默认熄灭LED 
} 
 
// 串口初始化 
static void MX_USART1_UART_Init(void) 
{ 
    huart1.Instance = USART1; 
    huart1.Init.BaudRate = 115200; 
    huart1.Init.WordLength = UART_WORDLENGTH_8B; 
    huart1.Init.StopBits = UART_STOPBITS_1; 
    huart1.Init.Parity = UART_PARITY_NONE; 
    huart1.Init.Mode = UART_MODE_TX_RX; 
    huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE; 
    huart1.Init.OverSampling = UART_OVERSAMPLING_16; 
    HAL_UART_Init(&huart1); 
}