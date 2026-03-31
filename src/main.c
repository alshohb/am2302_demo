#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(am2302_demo, LOG_LEVEL_INF);

#define DHT22_NODE DT_NODELABEL(dht22)

float heat_index(float t, float h)
{
    return -8.78469f
        + 1.61139f * t
        + 2.33854f * h
        - 0.14611f * t * h
        - 0.01230f * t * t
        - 0.01642f * h * h
        + 0.00221f * t * t * h
        + 0.00072f * t * h * h
        - 0.00000357f * t * t * h * h;
}

int main(void)
{
    const struct device *dev = DEVICE_DT_GET(DHT22_NODE);

    if (!device_is_ready(dev)) {
        LOG_ERR("AM2302 device not ready. Check wiring.");
        return -1;
    }

    LOG_INF("AM2302 ready. Reading every 3 seconds...");
    k_sleep(K_SECONDS(2));

    struct sensor_value temperature;
    struct sensor_value humidity;

    while (1) {
        int ret = sensor_sample_fetch(dev);
        if (ret < 0) {
            LOG_ERR("Failed to fetch sample: %d", ret);} 
        else {
            sensor_channel_get(dev, SENSOR_CHAN_AMBIENT_TEMP, &temperature);
            sensor_channel_get(dev, SENSOR_CHAN_HUMIDITY, &humidity);

            float t = sensor_value_to_double(&temperature);
            float h = sensor_value_to_double(&humidity);
            float hi = heat_index(t, h);
            int hi_int = (int)hi;
            int hi_dec = (int)((hi - hi_int) * 10);

            LOG_INF("Temp: %d.%d C | Humidity: %d.%d %% | Feels like: %d.%d C",
                    temperature.val1, temperature.val2 / 100000,
                    humidity.val1, humidity.val2 / 100000,
                    hi_int, hi_dec);
        }

        k_sleep(K_SECONDS(3));
    }

    return 0;
}