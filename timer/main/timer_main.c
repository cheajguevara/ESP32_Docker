#include <stdio.h>
#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "driver/gptimer.h"

// Helper to format ordinal numbers (1st, 2nd, 3rd, 4th...)
static const char* get_ordinal_suffix(uint32_t n) {
    if (n % 100 >= 11 && n % 100 <= 13) {
        return "th";
    }
    switch (n % 10) {
        case 1:  return "st";
        case 2:  return "nd";
        case 3:  return "rd";
        default: return "th";
    }
}

// Hardware Timer ISR Callback (runs every 100 ms)
static bool IRAM_ATTR timer_on_alarm_cb(gptimer_handle_t timer,
                                        const gptimer_alarm_event_data_t *edata,
                                        void *user_ctx) {
    static uint32_t isr_count = 0;
    isr_count++;

    BaseType_t high_task_awoken = pdFALSE;
    QueueHandle_t queue = (QueueHandle_t)user_ctx;

    // Send the interrupt count from ISR to the print task
    xQueueSendFromISR(queue, &isr_count, &high_task_awoken);

    return (high_task_awoken == pdTRUE);
}

void app_main(void) {
    // 1. Create a queue to pass interrupt counts from ISR to app_main
    QueueHandle_t timer_queue = xQueueCreate(10, sizeof(uint32_t));

    // 2. Configure the General Purpose Timer (1 MHz resolution -> 1 tick = 1 us)
    gptimer_handle_t gptimer = NULL;
    gptimer_config_t timer_config = {
        .clk_src = GPTIMER_CLK_SRC_DEFAULT,
        .direction = GPTIMER_COUNT_UP,
        .resolution_hz = 1000000, // 1 MHz (1 us per tick)
    };
    ESP_ERROR_CHECK(gptimer_new_timer(&timer_config, &gptimer));

    // 3. Configure the alarm for 100 ms (100,000 ticks) with auto-reload
    gptimer_alarm_config_t alarm_config = {
        .reload_count = 0,
        .alarm_count = 100000, // 100,000 us = 100 ms
        .flags.auto_reload_on_alarm = true,
    };
    ESP_ERROR_CHECK(gptimer_set_alarm_action(gptimer, &alarm_config));

    // 4. Register the ISR callback
    gptimer_event_callbacks_t cbs = {
        .on_alarm = timer_on_alarm_cb,
    };
    ESP_ERROR_CHECK(gptimer_register_event_callbacks(gptimer, &cbs, timer_queue));

    // 5. Enable and start the timer
    ESP_ERROR_CHECK(gptimer_enable(gptimer));
    ESP_ERROR_CHECK(gptimer_start(gptimer));

    printf("ESP32-C3 100ms Timer Started...\n");

    // 6. Wait for ISR events and print safely over UART
    uint32_t count = 0;
    while (1) {
        if (xQueueReceive(timer_queue, &count, portMAX_DELAY)) {
            printf("%lu%s interrupt\n", (unsigned long)count, get_ordinal_suffix(count));
        }
    }
}
