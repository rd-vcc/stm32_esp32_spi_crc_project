# STM32 ESP32 SPI CRC PROJECT
Chương trình kết nối giao thức SPI với STM32 là master, ESP32 là slave, tích hợp sửa lỗi bằng mã CRC-16.

## Dependencies
Sử dụng thư viện ESP32DMASPI (chương trình ESP32)

## Pinout
| Nhóm         | STM32F407              | ESP32-WROOM      |
|-------------|------------------------|------------------|
| SPI         | SPI2_SCK (PB10)        | HSPI_CLK (14)    |
|             | SPI2_MISO (PC2)        | HSPI_MISO (12)   |
|             | SPI2_MOSI (PC3)        | HSPI_MOSI (13)   |
|             | GPIO_Output (PA3)      | HSPI_CS (15)     |
|             | *(SPI2)*               | *(HSPI)*         |
| USART(debug)| USART2_TX (PD5)        | TX0              |
|             | USART2_RX (PD6)        | RX0              |
