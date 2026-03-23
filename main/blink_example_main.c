#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

static int pin_1 = 2;
static int pin_2 = 4;

void vTaskFunction(void *pvParametres)
{
    int etat = 1;
    const TickType_t xDelay250ms = pdMS_TO_TICKS(250);
    int *PIN = (int *)pvParametres;
    int LED_PIN = *PIN;

    gpio_reset_pin(LED_PIN);
    gpio_set_direction(LED_PIN, GPIO_MODE_OUTPUT);

    for (;;)
    {
        etat = !etat;
        gpio_set_level(LED_PIN, etat);
        vTaskDelay(xDelay250ms);
    }
}

void app_main(void)
{
    xTaskCreate(vTaskFunction, "Task 1", 2048, (void *)&pin_2, 1, NULL);
    xTaskCreate(vTaskFunction, "Task 2", 2048, (void *)&pin_1, 2, NULL);
    // ✅ PAS de vTaskStartScheduler() ici !
}