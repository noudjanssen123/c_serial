#ifndef SERIAL_H_
#define SERIAL_H_

#include <stdint.h>
#include <stddef.h>

typedef void * SerialPort;

typedef enum {
    BAUD_50 = 0000001,
    BAUD_75 = 0000002,
    BAUD_110 = 0000003,
    BAUD_134 = 0000004,
    BAUD_150 = 0000005,
    BAUD_200 = 0000006,
    BAUD_300 = 0000007,
    BAUD_600 = 0000010,
    BAUD_1200 = 0000011,
    BAUD_1800 = 0000012,
    BAUD_2400 = 0000013,
    BAUD_4800 = 0000014,
    BAUD_9600 = 0000015,
    BAUD_19200 = 0000016,
    BAUD_38400 = 0000017,
    BAUD_57600 = 0010001,
    BAUD_115200 = 0010002,
    BAUD_230400 = 0010003,
    BAUD_460800 = 0010004,
    BAUD_500000 = 0010005,
    BAUD_576000 = 0010006,
    BAUD_921600 = 0010007,
    BAUD_1000000 = 0010010,
    BAUD_1152000 = 0010011,
    BAUD_1500000 = 0010012,
    BAUD_2000000 = 0010013,
    BAUD_2500000 = 0010014,
    BAUD_3000000 = 0010015,
    BAUD_3500000 = 0010016,
    BAUD_4000000 = 0010017
} Baudrate;

typedef enum {
    PARITY_NONE,
    PARITY_ODD,
    PARITY_EVEN
} Parity;

typedef enum {
    DATASIZE_5,
    DATASIZE_6,
    DATASIZE_7,
    DATASIZE_8,
} DataSize;

typedef enum {
    STOPBITS_1,
    STOPBITS_2,
} StopBits;

typedef struct {
    char *port;
    Baudrate baud;
    Parity parity;
    DataSize datasize;
    StopBits stopbits;
} SerialParams;

#define DEFAULT_SERIAL_PARAMS { \
    .port = "", \
    .baud = BAUD_9600, \
    .parity = PARITY_NONE, \
    .datasize = DATASIZE_8, \
    .stopbits = STOPBITS_1 \
}

/**
 * @brief Open a serial port from the given parameters.
 * 
 * @param params 
 * @return SerialPort handle, NULL if failed to open.
 */
SerialPort OpenSerialPort(SerialParams *params);
/**
 * @brief Close a given serial port.
 * 
 * @note this destroys the SerialPort handle.
 * 
 * @param port 
 */
void CloseSerialPort(SerialPort port);
/**
 * @brief Write data to a serial port.
 * 
 * @param port 
 * @param pBuff 
 * @param len 
 */
void WriteToSerialPort(SerialPort port,const uint8_t *pBuff, size_t len);
/**
 * @brief Read data from the port.
 * 
 * @param port 
 * @param pBuff 
 * @param len 
 * @return size_t 
 */
size_t ReadFromSerialPort(SerialPort port,uint8_t *pBuff, size_t len);

#endif // SERIAL_H_