#ifndef CSERIAL_H_
#define CSERIAL_H_

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

typedef enum {
    CSERIAL_DATABITS_5,
    CSERIAL_DATABITS_6,
    CSERIAL_DATABITS_7,
    CSERIAL_DATABITS_8,
    CSERIAL_DATABITS_16,
} CSerialDataBits_t;

typedef enum {
    CSERIAL_STOPBITS_1,
    CSERIAL_STOPBITS_1_5,
    CSERIAL_STOPBITS_2
} CSerialStopBits_t;

typedef enum {
    CSERIAL_PARITY_NONE,
    CSERIAL_PARITY_EVEN,
    CSERIAL_PARITY_ODD,
    CSERIAL_PARITY_MARK,
    CSERIAL_PARITY_SPACE,
} CSerialParity_t;

typedef enum {
    CSERIAL_ERROR_NON,
    CSERIAL_ERROR_DEVICE_NOT_FOUND,
    CSERIAL_ERROR_DEVICE_NOT_OPENED,
    CSERIAL_ERROR_GETTING_PORT_PARAMS,
    CSERIAL_ERROR_UNRECOGNISED_BAUD,
    CSERIAL_ERROR_UNRECOGNISED_DATABITS,
    CSERIAL_ERROR_UNRECOGNISED_STOPBITS,
    CSERIAL_ERROR_UNRECOGNISED_PARITY,
} CSerialError_t;

typedef struct {
    const char *device;
    int baudrate;
    CSerialDataBits_t databits;
    CSerialStopBits_t stopbits;
    CSerialParity_t parity;
} CSerialConfig_t;

#define PortConfig_INIT_DEFAULT (CSerialConfig_t){ .device = NULL, .baudrate = 9600, .databits = CSERIAL_DATABITS_8, .stopbits = CSERIAL_STOPBITS_1, .parity = CSERIAL_PARITY_NONE } 

typedef void *CSerialPort_t;

/**
 * @brief Create a port handle instance.
 * 
 * @return CSerialPort_t 
 */
CSerialPort_t SerialPort_create();
/**
 * @brief Destroy a port handle instance.
 * 
 * @param handle 
 */
void SerialPort_destroy(CSerialPort_t handle);

CSerialError_t SerialPort_open(CSerialPort_t handle, const CSerialConfig_t *config);
bool SerialPort_is_open(CSerialPort_t handle);
void SerialPort_close(CSerialPort_t handle);

size_t SerialPort_write(CSerialPort_t handle,const void *buffer,size_t len);
size_t SerialPort_get_available(CSerialPort_t handle);
size_t SerialPort_read(CSerialPort_t handle, void *buffer,size_t len);

#endif // CSERIAL_H_