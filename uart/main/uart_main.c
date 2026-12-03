#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/uart.h"

#define UART_PORT      UART_NUM_0
#define UART_BUF_SIZE  1024

void app_main(void)
{
    const uart_config_t uart_config = {
        .baud_rate = 115200,
        .data_bits = UART_DATA_8_BITS,
        .parity    = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT,
    };

    ESP_ERROR_CHECK(uart_driver_install(UART_PORT, UART_BUF_SIZE * 2, 0, 0, NULL, 0));
    ESP_ERROR_CHECK(uart_param_config(UART_PORT, &uart_config));

    const char *banner = "\r\nESP32-C3 UART0 Echo Ready (type characters, Ctrl+] to exit)\r\n> ";
    uart_write_bytes(UART_PORT, banner, strlen(banner));

    uint8_t data[128];
    while (1) {
        int len = uart_read_bytes(UART_PORT, data, sizeof(data) - 1, pdMS_TO_TICKS(100));
        if (len > 0) {
            for (int i = 0; i < len; i++) {
                if (data[i] == '\r' || data[i] == '\n') {
                    uart_write_bytes(UART_PORT, "\r\n> ", 4);
                } else {
                    uart_write_bytes(UART_PORT, (const char *)&data[i], 1);
                }
            }
        }
    }
}
