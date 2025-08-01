#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "ina219.h"

#define I2C_PORT i2c0
#define I2C_SDA 16
#define I2C_SCL 17
#define I2C_FREQ 100

#define REFRESH_RATE_MS 1000
#define INA219_ALL_DATA 1

int main()
{
    stdio_init_all();

    // I2C Initialisation. Using it at 100Khz.
    i2c_init(I2C_PORT, I2C_FREQ * 1000);
    gpio_set_function(I2C_SDA, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL, GPIO_FUNC_I2C);
    gpio_pull_up(I2C_SDA);
    gpio_pull_up(I2C_SCL);

    ina219_t ina219 = ina219_get_default_config();
    ina219.i2c = I2C_PORT;
    ina219._max_expected_amps = 1.0f;
    ina219.shunt_resistor_value = 0.1f;
    ina219.gain = INA219_GAIN_4_160MV;
    ina219_status_t status = ina219_init_and_calibrate(ina219);
    if (status != INA219_OK) {
        printf("INA219 initialization failed!\n");
        return -1;
    }
    printf("INA219 initialized successfully!\n");

    ina219_data_t ina219_data = {0};
    while (true) {
        // Read voltage, current, and power
        #if INA219_ALL_DATA
        ina219_status_t status = ina219_read_data(ina219, &ina219_data);
        if (status != INA219_OK) {
            printf("Error reading INA219 data: %d\n", status);
            continue;
        }
        #else
        ina219_read_voltage(ina219, &ina219_data.voltage_v);
        ina219_read_current(ina219, &ina219_data.current_a);
        ina219_read_power(ina219, &ina219_data.power_w);
        ina219_read_shunt_voltage(ina219, &ina219_data.shunt_voltage_v);
        #endif

        // Print the data
        printf("INA219 Data:\n");
        printf("Bus Voltage: %.2f V\n", ina219_data.voltage_v);
        printf("Current: %.2f mA\n", ina219_data.current_a * 1000.0f);
        printf("Power: %.2f mW\n", ina219_data.power_w * 1000.0f);
        printf("Shunt Voltage: %.2f mV\n", ina219_data.shunt_voltage_v * 1000.0f);
        printf("-------------------------\n");
        sleep_ms(REFRESH_RATE_MS);
    }
}
