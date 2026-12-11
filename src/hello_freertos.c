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
#include "pico/sleep.h"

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

// int main(void) {
//     gpio_init(LED_PIN);
//     gpio_set_dir(LED_PIN, GPIO_OUT);
//     gpio_put(LED_PIN, toggle);

//     gpio_init(IN_PIN);
//     gpio_set_dir(IN_PIN, GPIO_IN);


//     gpio_set_irq_enabled_with_callback(IN_PIN, GPIO_IRQ_EDGE_RISE, true, irq_callback);

//     while(true) {
//         __wfi();
//     }
// }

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


// /**
//  * Code from the sleep demo
//  */
// static bool awake;

// static void alarm_sleep_callback(uint alarm_id) {
//     printf("alarm woke us up\n");
//     uart_default_tx_wait_blocking();
//     awake = true;
//     hardware_alarm_set_callback(alarm_id, NULL);
//     hardware_alarm_unclaim(alarm_id);
// }

// int main() {

//     stdio_init_all();
//     printf("Hello Alarm Sleep!\n");

//     do {
//         printf("Awake for 10 seconds\n");
//         sleep_ms(1000 * 10);

//         printf("Switching to XOSC\n");

//         // Wait for the fifo to be drained so we get reliable output
//         uart_default_tx_wait_blocking();

//         // Set the crystal oscillator as the dormant clock source, UART will be reconfigured from here
//         // This is only really necessary before sending the pico dormant but running from xosc while asleep saves power
//         sleep_run_from_xosc();
//         awake = false;

//         // Go to sleep until the alarm interrupt is generated after 10 seconds
//         printf("Sleeping for 10 seconds\n");
//         uart_default_tx_wait_blocking();

//         if (sleep_goto_sleep_for(10000, &alarm_sleep_callback)) {
//             // Make sure we don't wake
//             while (!awake) {
//                 printf("Should be sleeping\n");
//             }
//         }

//         // Re-enabling clock sources and generators.
//         sleep_power_up();
//     } while(true);

//     return 0;
// }

#define WAKE_GPIO 14

int main() {
    stdio_init_all();
    printf("Hello Dormant GPIO!\n");

    printf("Test starting in 10s\n");
    sleep_ms(10000);

    while(true) {
        printf("Switching to XOSC\n");
        uart_default_tx_wait_blocking();

        // Set the crystal oscillator as the dormant clock source, UART will be reconfigured from here
        // This is necessary before sending the pico into dormancy
        sleep_run_from_xosc();

        printf("Going dormant until GPIO %d goes edge high\n", WAKE_GPIO);
        uart_default_tx_wait_blocking();

        // Go to sleep until we see a high edge on GPIO 10
        sleep_goto_dormant_until_edge_high(WAKE_GPIO);

        // Re-enabling clock sources and generators.
        sleep_power_up();
        printf("Now awake for 10s\n");
        sleep_ms(1000 * 10);
    }

    return 0;
}