#ifndef CRC_CHECKSUM_H
#define CRC_CHECKSUM_H

#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Tính toán mã CRC của 1 mảng
 * @param buffer: Mảng dữ liệu (ví dụ 256 bytes)
 * @param length: Tổng độ dài mảng (ví dụ 256)
 * @return uint16_t mã CRC
 */

uint16_t calculateCRC16(uint8_t *buffer, uint16_t length) {
    uint16_t crc = 0xFFFF;
    for (uint16_t pos = 0; pos < length; pos++) {
        crc ^= (uint16_t)buffer[pos];    // XOR byte vào 8 bit thấp của CRC
        for (int i = 8; i != 0; i--) {    // Lặp qua từng bit
            if ((crc & 0x0001) != 0) {   // Nếu bit cuối là 1
                crc >>= 1;               // Dịch phải
                crc ^= 0xA001;           // XOR với đa thức (polynomial)
            } else {
                crc >>= 1;               // Nếu bit cuối là 0, chỉ dịch phải
            }
        }
    }
    return crc;
}

/**
 * @brief Gán mã CRC vào 2 byte cuối của mảng
 * @param buffer: Mảng dữ liệu (ví dụ 256 bytes)
 * @param length: Tổng độ dài mảng (ví dụ 256)
 */
void packCRC16(uint8_t *buffer, uint16_t length) {
    // Tính CRC cho phần dữ liệu (bỏ qua 2 byte cuối dành cho chính nó)
    uint16_t crc = calculateCRC16(buffer, length - 2);
    
    // Gán vào 2 byte cuối (Little Endian - chuẩn Modbus)
    buffer[length - 2] = (uint8_t)(crc & 0xFF);        // Byte thấp
    buffer[length - 1] = (uint8_t)((crc >> 8) & 0xFF); // Byte cao
}

/**
 * @brief Kiểm tra tính đúng đắn của CRC
 * @return true nếu khớp, false nếu sai dữ liệu
 */
bool isCRC16Valid(uint8_t *buffer, uint16_t length) {
    uint16_t received_crc = buffer[length - 2] | (buffer[length - 1] << 8);
    uint16_t calculated_crc = calculateCRC16(buffer, length - 2);
    return (received_crc == calculated_crc);
}

#endif // CRC_CHECKSUM_H
