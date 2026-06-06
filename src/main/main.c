#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_system.h"
#include "nvs_flash.h"
#include "led.h"
#include "lcd.h"
#include "camera.h"
#include "xl9555.h"
#include "temp_sensor.h"

i2c_obj_t i2c0_master;
static volatile bool s_camera_mode = false;
static volatile bool s_camera_ready = false;

void app_main(void)
{
    uint8_t x = 0;
    int16_t temp;
    esp_err_t ret;

    ret = nvs_flash_init();

    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND)
    {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }

    led_init();
    i2c0_master = iic_init(I2C_NUM_0);
    spi2_init();
    xl9555_init(i2c0_master);
    lcd_init();
    temperature_sensor_init();

    lcd_show_string(30, 50, 200, 16, 16, "ESP32", RED);
    lcd_show_string(30, 70, 200, 16, 16, "Camera Display", RED);
    lcd_show_string(30, 90, 200, 16, 16, "ATOM@ALIENTEK", RED);
    lcd_show_string(30, 120, 200, 16, 16, "TEMPERATE: 00.00C", BLUE);
    lcd_show_string(30, 150, 200, 16, 16, "KEY0: Camera mode", BLUE);

    while (1)
    {
        if (xl9555_key_scan(0) == KEY0_PRES)
        {
            if (!s_camera_ready)
            {
                lcd_show_string(30, 150, 200, 16, 16, "Camera init...     ", BLUE);

                if (camera_init() == 0)
                {
                    s_camera_ready = true;
                    s_camera_mode = true;
                    lcd_clear(BLACK);
                }
                else
                {
                    lcd_show_string(30, 150, 200, 16, 16, "Camera not found!  ", RED);
                }
            }
            else
            {
                s_camera_mode = !s_camera_mode;

                if (s_camera_mode)
                {
                    lcd_clear(BLACK);
                }
                else
                {
                    lcd_clear(WHITE);
                    lcd_show_string(30, 50, 200, 16, 16, "ESP32", RED);
                    lcd_show_string(30, 70, 200, 16, 16, "Temperature TEST", RED);
                    lcd_show_string(30, 90, 200, 16, 16, "ATOM@ALIENTEK", RED);
                    lcd_show_string(30, 120, 200, 16, 16, "TEMPERATE: 00.00C", BLUE);
                }
            }
        }

        if (s_camera_mode && s_camera_ready)
        {
            camera_show(0, 0);
        }
        else
        {
            temp = sensor_get_temperature();

            if (temp < 0)
            {
                temp = -temp;
                lcd_show_string(30 + 10 * 8, 120, 16, 16, 16, "-", BLUE);
            }
            else
            {
                lcd_show_string(30 + 10 * 8, 120, 16, 16, 16, " ", BLUE);
            }
            lcd_show_xnum(30 + 11 * 8, 120, temp, 2, 16, 0, BLUE);
            lcd_show_xnum(30 + 14 * 8, 120, temp * 100 % 100, 2, 16, 0x80, BLUE);
        }

        x++;
        if (x % 30 == 0)
        {
            LED_TOGGLE();
        }

        vTaskDelay(5);
    }
}
