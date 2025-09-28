<img width=100% src="https://capsule-render.vercel.app/api?type=waving&color=307000&height=120&section=header"/>

# 🌡️ Monitoramento de Temperatura e Umidade com RP2040 + AHT10 + SSD1306

Este projeto utiliza o **Raspberry Pi Pico (RP2040)** para monitorar a **temperatura** e **umidade relativa do ar** com o sensor **AHT10**.  
Os valores lidos são exibidos tanto via **serial** quanto em um **display OLED SSD1306** conectado via I²C.

## 🛠️ Componentes Utilizados

- Raspberry Pi Pico (BitDogLab)
- Sensor de Temperatura e Umidade **AHT10**
- Display OLED **SSD1306** (I²C, 128x64)

## 📡 Conexões

### AHT10 (endereços I²C padrão `0x38`):

| AHT10 | Pico (RP2040) |
|-------|---------------|
| VCC   | 3V3           |
| GND   | GND           |
| SDA   | GP0           |
| SCL   | GP1           |

### SSD1306 (endereços I²C padrão `0x3C`):

| SSD1306 | Pico (RP2040) |
|---------|---------------|
| VCC     | 3V3           |
| GND     | GND           |
| SDA     | GP4 *(PICO_DEFAULT_I2C_SDA_PIN)* |
| SCL     | GP5 *(PICO_DEFAULT_I2C_SCL_PIN)* |

## ⚙️ Funcionalidades

- Inicializa o sensor **AHT10** e solicita leituras periódicas.
- Converte os dados brutos em **graus Celsius (°C)** e **umidade relativa (%)**.
- Exibe os valores no **terminal serial** e no **display SSD1306**.
- Mensagem de erro em caso de falha na leitura.