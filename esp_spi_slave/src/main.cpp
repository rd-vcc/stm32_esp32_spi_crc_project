#include <Arduino.h>
#include <ESP32DMASPISlave.h>
#include "helper.h"
#include "crc_checksum.h"

ESP32DMASPI::Slave slave;

static constexpr size_t BUFFER_SIZE = 512; // should be multiple of 4
static constexpr size_t QUEUE_SIZE = 1;
uint8_t *dma_tx_buf; // transmit buffer
uint8_t *dma_rx_buf; // receive buffer

void setup()
{
    Serial.begin(115200);

    delay(2000);

    // to use DMA buffer, use these methods to allocate buffer
    dma_tx_buf = slave.allocDMABuffer(BUFFER_SIZE);
    dma_rx_buf = slave.allocDMABuffer(BUFFER_SIZE);

    slave.setDataMode(SPI_MODE0);           // default: SPI_MODE0
    slave.setMaxTransferSize(BUFFER_SIZE);  // default: 4092 bytes
    slave.setQueueSize(QUEUE_SIZE);         // default: 1

    // begin() after setting
    slave.begin(HSPI);  // default: HSPI (please refer README for pin assignments)

    Serial.println("start spi slave");
}

void loop()
{

    // if no transaction is in flight and all results are handled, queue new transactions
    if (slave.hasTransactionsCompletedAndAllResultsHandled()) {
        // initialize tx/rx buffers
        /////// Serial.println("initialize tx/rx buffers");
        initializeBuffers(dma_tx_buf, dma_rx_buf, BUFFER_SIZE, 0);

        // queue transaction and trigger it right now
        slave.queue(dma_tx_buf, dma_rx_buf, BUFFER_SIZE);
        slave.trigger();

        /////// Serial.println("wait for the completion of the queued transactions...");
    }

    // you can do some other stuff here
    // ...

    // NOTE: you can't touch dma_tx/rx_buf because it's in-flight in the background

    // if all transactions are completed and all results are ready, handle results
    if (slave.hasTransactionsCompletedAndAllResultsReady(QUEUE_SIZE)) {
        // process received data from slave
        /// Serial.println("all queued transactions completed. start verifying received data from slave");

        // get the oldest transfer result
        size_t received_bytes = slave.numBytesReceived();

        // // verify and dump difference with received data
        // // NOTE: we need only 1st results (received_bytes[0])
        // if (verifyAndDumpDifference("slave", dma_tx_buf, BUFFER_SIZE, "master", dma_rx_buf, received_bytes)) {
        //     Serial.println("successfully received expected data from master");
        // } else {
        //     Serial.println("Unexpected difference found between master/slave data");
        // }

        // verify buffer size
        if(received_bytes != BUFFER_SIZE) {
          Serial.printf("ERROR: expected %d bytes, received %d bytes\n\r", BUFFER_SIZE, received_bytes);
        //   dumpFullBuffer(dma_rx_buf, received_bytes);
          return;
        }
            
        // verify CRC16
        if(isCRC16Valid(dma_rx_buf, BUFFER_SIZE)) {
          Serial.printf("=== CRC OK! Received: %s ===\n\r", (char*)dma_rx_buf);
        } else {
          Serial.printf("=== CRC ERROR! Received: %s ===\n\r", (char*)dma_rx_buf);
          dumpFullBuffer(dma_rx_buf, BUFFER_SIZE);
        }
        Serial.printf("CRC Bytes -> [%d]: %02X, [%d]: %02X\n\r", 
              BUFFER_SIZE - 2, dma_rx_buf[BUFFER_SIZE - 2], 
              BUFFER_SIZE - 1, dma_rx_buf[BUFFER_SIZE - 1]);
    }
}