#include <stdio.h>
#include <stdbool.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "nvs_flash.h"
#include "mqtt_client.h"
#include "wifi.h"

#define GREEN_MS 4000
#define YELLOW_MS 1500
#define ALL_RED_MS 1000
#define BROKER_URI "mqtt://100.101.76.246:1883"
#define TOPIC "traffic/status"

static const char *TAG = "traffic_lights";
static bool mqtt_connected = false;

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

static void mqtt_event_handler(void *arg,
                               esp_event_base_t base,
                               int32_t event_id,
                               void *event_data)
{
    esp_mqtt_event_handle_t event = event_data;

    if (event_id == MQTT_EVENT_CONNECTED)
    {
        ESP_LOGI(TAG, "Connected to MQTT broker");
        mqtt_connected = true;
        esp_mqtt_client_publish(event->client, TOPIC, "Traffic controller online", 0, 1, 0);
    }
    else if (event_id == MQTT_EVENT_DISCONNECTED)
    {
        ESP_LOGW(TAG, "Disconnected from MQTT broker");
        mqtt_connected = false;
    }
}

void app_main(void)
{
    ESP_ERROR_CHECK(nvs_flash_init());
    wifi_init_sta();

    esp_mqtt_client_config_t cfg = {
        .broker.address.uri = BROKER_URI,
    };

    esp_mqtt_client_handle_t client = esp_mqtt_client_init(&cfg);
    esp_mqtt_client_register_event(client, ESP_EVENT_ANY_ID, mqtt_event_handler, NULL);
    esp_mqtt_client_start(client);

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
        const char *state1 = "Light 1: GREEN  | Light 2: RED";
        ESP_LOGI(TAG, "%s", state1);
        set_traffic_light(&tl1, 0, 0, 1);
        set_traffic_light(&tl2, 1, 0, 0);
        if (mqtt_connected)
        {
            esp_mqtt_client_publish(client, TOPIC, state1, 0, 1, 0);
        }
        vTaskDelay(pdMS_TO_TICKS(GREEN_MS));

        const char *state2 = "Light 1: YELLOW | Light 2: RED";
        ESP_LOGI(TAG, "%s", state2);
        set_traffic_light(&tl1, 0, 1, 0);
        set_traffic_light(&tl2, 1, 0, 0);
        if (mqtt_connected)
        {
            esp_mqtt_client_publish(client, TOPIC, state2, 0, 1, 0);
        }
        vTaskDelay(pdMS_TO_TICKS(YELLOW_MS));

        const char *state3 = "Light 1: RED    | Light 2: RED";
        ESP_LOGI(TAG, "%s", state3);
        set_traffic_light(&tl1, 1, 0, 0);
        set_traffic_light(&tl2, 1, 0, 0);
        if (mqtt_connected)
        {
            esp_mqtt_client_publish(client, TOPIC, state3, 0, 1, 0);
        }
        vTaskDelay(pdMS_TO_TICKS(ALL_RED_MS));

        const char *state4 = "Light 1: RED    | Light 2: GREEN";
        ESP_LOGI(TAG, "%s", state4);
        set_traffic_light(&tl1, 1, 0, 0);
        set_traffic_light(&tl2, 0, 0, 1);
        if (mqtt_connected)
        {
            esp_mqtt_client_publish(client, TOPIC, state4, 0, 1, 0);
        }
        vTaskDelay(pdMS_TO_TICKS(GREEN_MS));

        const char *state5 = "Light 1: RED    | Light 2: YELLOW";
        ESP_LOGI(TAG, "%s", state5);
        set_traffic_light(&tl1, 1, 0, 0);
        set_traffic_light(&tl2, 0, 1, 0);
        if (mqtt_connected)
        {
            esp_mqtt_client_publish(client, TOPIC, state5, 0, 1, 0);
        }
        vTaskDelay(pdMS_TO_TICKS(YELLOW_MS));

        const char *state6 = "Light 1: RED    | Light 2: RED";
        ESP_LOGI(TAG, "%s", state6);
        set_traffic_light(&tl1, 1, 0, 0);
        set_traffic_light(&tl2, 1, 0, 0);
        if (mqtt_connected)
        {
            esp_mqtt_client_publish(client, TOPIC, state6, 0, 1, 0);
        }
        vTaskDelay(pdMS_TO_TICKS(ALL_RED_MS));
    }
}
