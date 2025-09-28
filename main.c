#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "display/ssd1306_i2c.h"

// Área de renderização do display
struct render_area frame_area = {
    start_col: 0,
    end_col : SSD1306_WIDTH - 1,
    start_page : 0,
    end_page : SSD1306_NUM_PAGES - 1
    };

// Buffer para o display
uint8_t buf[SSD1306_BUF_LEN];

// Endereço I2C padrão do AHT10
#define AHT10_ADDR 0x38

// Pinos I2C no RP2040 (ajuste conforme seu hardware)
#define I2C_PORT i2c0
#define SDA_PIN 0
#define SCL_PIN 1

// Inicialização do sensor
void aht10_init() {
    uint8_t init_cmd[3] = {0xE1, 0x08, 0x00};
    i2c_write_blocking(I2C_PORT, AHT10_ADDR, init_cmd, 3, false);
    sleep_ms(300); // tempo de inicialização
}

// Solicita uma medição ao AHT10
void aht10_trigger_measurement() {
    uint8_t measure_cmd[3] = {0xAC, 0x33, 0x00};
    i2c_write_blocking(I2C_PORT, AHT10_ADDR, measure_cmd, 3, false);
    sleep_ms(80); // tempo de conversão típico (75ms)
}

// Lê dados crus e converte para temperatura/umidade
bool aht10_read(float *temperature, float *humidity) {
    uint8_t raw_data[6];
    int ret = i2c_read_blocking(I2C_PORT, AHT10_ADDR, raw_data, 6, false);

    if (ret < 0) {
        return false; // falha na leitura
    }

    // Checa se o bit de busy está setado
    if (raw_data[0] & 0x80) {
        return false; // sensor ainda ocupado
    }

    // Extrair umidade (20 bits)
    uint32_t hum_raw = ((uint32_t)(raw_data[1]) << 12) |
                       ((uint32_t)(raw_data[2]) << 4)  |
                       ((raw_data[3] & 0xF0) >> 4);

    // Extrair temperatura (20 bits)
    uint32_t temp_raw = (((uint32_t)(raw_data[3] & 0x0F)) << 16) |
                        ((uint32_t)(raw_data[4]) << 8) |
                        (raw_data[5]);

    *humidity = ((float)hum_raw / 1048576.0f) * 100.0f;       // [%]
    *temperature = ((float)temp_raw / 1048576.0f) * 200.0f - 50.0f; // [°C]

    return true;
}

int main() {
    stdio_init_all();
    sleep_ms(2000); // espera a inicialização da porta serial

    //configuração do display ssd1306
    i2c_init(i2c_default, 400 * 1000);
    gpio_set_function(PICO_DEFAULT_I2C_SDA_PIN, GPIO_FUNC_I2C);
    gpio_set_function(PICO_DEFAULT_I2C_SCL_PIN, GPIO_FUNC_I2C);
    gpio_pull_up(PICO_DEFAULT_I2C_SDA_PIN);
    gpio_pull_up(PICO_DEFAULT_I2C_SCL_PIN);
    SSD1306_init();

    calc_render_area_buflen(&frame_area);
    memset(buf, 0, SSD1306_BUF_LEN);
    

    render(buf, &frame_area);

    // Inicializa I2C
    i2c_init(I2C_PORT, 100 * 1000); // 100kHz
    gpio_set_function(SDA_PIN, GPIO_FUNC_I2C);
    gpio_set_function(SCL_PIN, GPIO_FUNC_I2C);
    gpio_pull_up(SDA_PIN);
    gpio_pull_up(SCL_PIN);

    sleep_ms(100);

    printf("Inicializando AHT10...\n");
    aht10_init();

    while (true) {
        aht10_trigger_measurement();

        float temperature = 0.0f, humidity = 0.0f;
        if (aht10_read(&temperature, &humidity)) {
            printf("Temperatura: %.2f °C, Umidade: %.2f %%\n", temperature, humidity);

            // Converte o valor do sensor para string
            char humidity_str[16];
            sprintf(humidity_str, "Umid ar= %.1f%%", humidity);
            char temp_str[16];
            sprintf(temp_str, "Temp= %.1f C", temperature);
            
            // Atualiza o display
            memset(buf, 0, SSD1306_BUF_LEN);
            WriteString(buf, 5, 8, "Sensor AHT10");
            WriteString(buf, 5, 24, humidity_str);
            WriteString(buf, 5, 40, temp_str);
            render(buf, &frame_area);
        } else {
            printf("Falha na leitura do AHT10!\n");

            // Atualiza o display
            memset(buf, 0, SSD1306_BUF_LEN);
            WriteString(buf, 5, 8, "Falha na");
            WriteString(buf, 5, 24, "leitura do");
            WriteString(buf, 5, 40, "AHT10");
            render(buf, &frame_area);
        }

        sleep_ms(1000); // lê a cada 2 segundos
    }

    return 0;
}