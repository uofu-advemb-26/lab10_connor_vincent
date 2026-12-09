/**
 * Copyright (c) 2022 Raspberry Pi (Trading) Ltd.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <stdio.h>

#include "FreeRTOS.h"
#include "task.h"

#include "pico/stdlib.h"
#include "pico/multicore.h"
#include "pico/cyw43_arch.h"

bool on = pdTRUE;

#define MAIN_TASK_PRIORITY      ( tskIDLE_PRIORITY + 1UL )
#define MAIN_TASK_STACK_SIZE configMINIMAL_STACK_SIZE
const uint LED_PIN = 15;

void main_task(__unused void *params) {
    while(true) {
        gpio_put(LED_PIN, on);
        on = !on;
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

int main(void) {
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    while(true) {
        gpio_put(LED_PIN, on);
        sleep_ms(500);
        gpio_put(LED_PIN, !on);
        sleep_ms(500);
    }
}

// int main( void )
// {
//     stdio_init_all();
//     gpio_init(LED_PIN);
//     gpio_set_dir(LED_PIN, GPIO_OUT);
//     const char *rtos_name;
//     rtos_name = "FreeRTOS";
//     TaskHandle_t task;
//     xTaskCreate(main_task, "MainThread",
//                 MAIN_TASK_STACK_SIZE, NULL, MAIN_TASK_PRIORITY, &task);
//     vTaskStartScheduler();
//     return 0;
// }
