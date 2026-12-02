#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"

#define GREEN_MS 4000
#define YELLOW_MS 1500
#define ALL_RED_MS 1000
#define BROKER_URI "mqtt://100.101.76.246"

static const char *TAG = "traffic_lights";

typedef struct
{
    gpio_num_t red;
    gpio_num_t yellow;
    gpio_num_t green;
} traffic_light_t;

void init_traffic_light(const traffic_light_t *tl)
{
    gpio_num_t pins[] = {tl->red, tl->yellow, tl->green};
    for (int i = 0; i < 3; i++)
    {
        gpio_reset_pin(pins[i]);
        ESP_ERROR_CHECK(gpio_set_direction(pins[i], GPIO_MODE_OUTPUT));
    }
}

void set_traffic_light(const traffic_light_t *tl, int r, int y, int g)
{
    gpio_set_level(tl->red, r);
    gpio_set_level(tl->yellow, y);
    gpio_set_level(tl->green, g);
}

void app_main(void)
{
    traffic_light_t tl1 = {
        .red = GPIO_NUM_25,
        .yellow = GPIO_NUM_33,
        .green = GPIO_NUM_32};

    traffic_light_t tl2 = {
        .red = GPIO_NUM_14,
        .yellow = GPIO_NUM_27,
        .green = GPIO_NUM_26};

    init_traffic_light(&tl1);
    init_traffic_light(&tl2);

    while (1)
    {
        ESP_LOGI(TAG, "Light 1: GREEN  | Light 2: RED");
        set_traffic_light(&tl1, 0, 0, 1);
        set_traffic_light(&tl2, 1, 0, 0);
        vTaskDelay(pdMS_TO_TICKS(GREEN_MS));

        ESP_LOGI(TAG, "Light 1: YELLOW | Light 2: RED");
        set_traffic_light(&tl1, 0, 1, 0);
        set_traffic_light(&tl2, 1, 0, 0);
        vTaskDelay(pdMS_TO_TICKS(YELLOW_MS));

        ESP_LOGI(TAG, "Light 1: RED    | Light 2: RED");
        set_traffic_light(&tl1, 1, 0, 0);
        set_traffic_light(&tl2, 1, 0, 0);
        vTaskDelay(pdMS_TO_TICKS(ALL_RED_MS));

        ESP_LOGI(TAG, "Light 1: RED    | Light 2: GREEN");
        set_traffic_light(&tl1, 1, 0, 0);
        set_traffic_light(&tl2, 0, 0, 1);
        vTaskDelay(pdMS_TO_TICKS(GREEN_MS));

        ESP_LOGI(TAG, "Light 1: RED    | Light 2: YELLOW");
        set_traffic_light(&tl1, 1, 0, 0);
        set_traffic_light(&tl2, 0, 1, 0);
        vTaskDelay(pdMS_TO_TICKS(YELLOW_MS));

        ESP_LOGI(TAG, "Light 1: RED    | Light 2: RED");
        set_traffic_light(&tl1, 1, 0, 0);
        set_traffic_light(&tl2, 1, 0, 0);
        vTaskDelay(pdMS_TO_TICKS(ALL_RED_MS));
    }
}
