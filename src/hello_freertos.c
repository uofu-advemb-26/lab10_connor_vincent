/**
 * Copyright (c) 2022 Raspberry Pi (Trading) Ltd.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <stdio.h>
#pragma GCC optimize ("O0")

#include "FreeRTOS.h"
#include "task.h"

#include "pico/stdlib.h"
#include <pico/sync.h>
#include "pico/multicore.h"
#include "pico/cyw43_arch.h"

bool on = pdTRUE;

#define MAIN_TASK_PRIORITY      ( tskIDLE_PRIORITY + 1UL )
#define MAIN_TASK_STACK_SIZE configMINIMAL_STACK_SIZE

const uint LED_PIN = 15;
const uint IN_PIN = 14;
bool toggle = pdTRUE;

// void main_task(__unused void *params) {
//     while(true) {
//         gpio_put(LED_PIN, on);
//         on = !on;
//         vTaskDelay(pdMS_TO_TICKS(500));
//     }
// }

void irq_callback(uint gpio, uint32_t event_mask)
{
    if (gpio != IN_PIN) return;
    toggle = !toggle;
    if (event_mask & GPIO_IRQ_EDGE_RISE) {
        gpio_put(LED_PIN, toggle);
    }
}

int main(void) {
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);
    gpio_put(LED_PIN, toggle);

    gpio_init(IN_PIN);
    gpio_set_dir(IN_PIN, GPIO_IN);


    gpio_set_irq_enabled_with_callback(IN_PIN, GPIO_IRQ_EDGE_RISE, true, irq_callback);

    while(true) {
        __wfi();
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
