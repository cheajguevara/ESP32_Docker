#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

void app_main(void)
{
    printf("Starting my_app on ESP32-C3 QEMU!\n");

    for (int i = 1; i <= 5; i++) {
        printf("Tick %d/5\n", i);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }

    printf("my_app finished.\n");
}
