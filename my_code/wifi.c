


void wifi_ap_init(void)
{
    HAL_Delay(1000);

    HAL_UART_Transmit(&huart1, (uint8_t*)"AT+RST\r\n", strlen("AT+RST\r\n"), 1000);
    HAL_Delay(3000);

    HAL_UART_Transmit(&huart1, (uint8_t*)"AT+CWMODE=2\r\n", strlen("AT+CWMODE=2\r\n"), 1000);
    HAL_Delay(1000);

    HAL_UART_Transmit(&huart1, (uint8_t*)"AT+CWSAP=\"ESP8266\",\"12345678\",6,3\r\n",
                      strlen("AT+CWSAP=\"ESP8266\",\"12345678\",6,3\r\n"), 1000);
    HAL_Delay(1000);

    HAL_UART_Transmit(&huart1, (uint8_t*)"AT+CIPMUX=1\r\n", strlen("AT+CIPMUX=1\r\n"), 1000);
    HAL_Delay(1000);

    HAL_UART_Transmit(&huart1, (uint8_t*)"AT+CIPSERVER=1,8080\r\n",
                      strlen("AT+CIPSERVER=1,8080\r\n"), 1000);
    HAL_Delay(1000);

    // 使能NVIC中的USART1中断
    HAL_NVIC_EnableIRQ(USART1_IRQn);
    // 使能USART RXNE中断
    __HAL_UART_ENABLE_IT(&huart1, UART_IT_RXNE);
    // 启动中断接收
    HAL_UART_Receive_IT(&huart1, &wifi_data, 1);
}

