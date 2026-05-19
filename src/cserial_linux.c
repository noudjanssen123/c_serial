#include "cserial.h"

#include <stdlib.h>
#include <sys/types.h>
#include <sys/shm.h>
#include <termios.h>
#include <string.h>
#include <stdio.h>
#include <sys/time.h>
// File control definitions
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <assert.h>

typedef struct {
    CSerialConfig_t config;
    int fd;
} Port_t;
#define Port_INIT_DEFAULT (Port_t){ .config = PortConfig_INIT_DEFAULT, .fd = -1 }

speed_t baud_to_speed(int baud)
{
    switch (baud)
    {
    case 110  :     return B110; break;
    case 300  :     return B300; break;
    case 600  :     return B600; break;
    case 1200 :     return B1200; break;
    case 2400 :     return B2400; break;
    case 4800 :     return B4800; break;
    case 9600 :     return B9600; break;
    case 19200 :    return B19200; break;
    case 38400 :    return B38400; break;
    case 57600 :    return B57600; break;
    case 115200 :   return B115200; break;
#if defined (B230400)
    case 230400 :   return B230400; break;
#endif
#if defined (B460800)
    case 460800 :   return B460800; break;
#endif
#if defined (B500000)
    case 500000 :   return B500000; break;
#endif
#if defined (B576000)
    case 576000 :   return B576000; break;
#endif
#if defined (B921600)
    case 921600 :   return B921600; break;
#endif
#if defined (B1000000)
    case 1000000 :   return B1000000; break;
#endif
#if defined (B1152000)
    case 1152000 :   return B1152000; break;
#endif
#if defined (B1500000)
    case 1500000 :   return B1500000; break;
#endif
#if defined (B2000000)
    case 2000000 :   return B2000000; break;
#endif
#if defined (B2500000)
    case 2500000 :   return B2500000; break;
#endif
#if defined (B3000000)
    case 3000000 :   return B3000000; break;
#endif
#if defined (B3500000)
    case 3500000 :   return B3500000; break;
#endif
#if defined (B4000000)
    case 4000000 :   return B4000000; break;
#endif
    default : return 0;
    }
}

int databits_to_flags(CSerialDataBits_t databits)
{
    switch (databits)
    {
    case CSERIAL_DATABITS_5: return CS5;
    case CSERIAL_DATABITS_6: return CS6;
    case CSERIAL_DATABITS_7: return CS7;
    case CSERIAL_DATABITS_8: return CS8;
    default: return -1;
    }
    return -1;
}
int stopbits_to_flags(CSerialStopBits_t stopbits)
{
    switch(stopbits) {
        case CSERIAL_STOPBITS_1: return 0;
        case CSERIAL_STOPBITS_2: return CSTOPB;
        default: return -1;
    }
    return -1;
}
int parity_to_flags(CSerialParity_t parity)
{
    switch(parity) {
        case CSERIAL_PARITY_NONE: return 0;
        case CSERIAL_PARITY_EVEN: return PARENB;
        case CSERIAL_PARITY_ODD: return (PARENB | PARODD);
        //mark and space parity not supported
        default: return -9;
    }

    return -1;
}

CSerialPort_t SerialPort_create()
{
    Port_t *port = malloc(sizeof(Port_t));
    if (port)
    {
        *port = Port_INIT_DEFAULT;
    }
    return port;
}

void SerialPort_destroy(CSerialPort_t handle)
{
    if (SerialPort_is_open(handle))
    {
        SerialPort_close(handle);
    }
    free(handle);
}

CSerialError_t SerialPort_open(CSerialPort_t handle, const CSerialConfig_t *config)
{
    assert(handle != NULL);
    Port_t *port = handle;

    port->fd = open(config->device,O_RDWR | O_NOCTTY | O_NDELAY);

    if (port->fd == -1)
    {
        return CSERIAL_ERROR_DEVICE_NOT_OPENED;
    }
    fcntl(port->fd, F_SETFL, O_NDELAY);
    
    struct termios options;
    tcgetattr(port->fd, &options);
    memset(&options,0,sizeof(options));

    const speed_t speed = baud_to_speed(config->baudrate);
    const int databits_flag = databits_to_flags(config->databits);
    const int stopbits_flag = stopbits_to_flags(config->stopbits);
    const int parity_flag = parity_to_flags(config->parity);

    if (speed == 0)
    {
        return CSERIAL_ERROR_UNRECOGNISED_BAUD;
    }
    if (databits_flag == -1)
    {
        return CSERIAL_ERROR_UNRECOGNISED_DATABITS;
    }
    if (stopbits_flag == -1)
    {
        return CSERIAL_ERROR_UNRECOGNISED_STOPBITS;
    }
    if (parity_flag == -1)
    {
        return CSERIAL_ERROR_UNRECOGNISED_PARITY;
    }

    // Set the baud rate
    cfsetispeed(&options, speed);
    cfsetospeed(&options, speed);

    // Configure the device : data bits, stop bits, parity, no control flow
    // Ignore modem control lines (CLOCAL) and Enable receiver (CREAD)
    options.c_cflag |= ( CLOCAL | CREAD | databits_flag | parity_flag | stopbits_flag);
    options.c_iflag |= ( IGNPAR | IGNBRK );
    // Timer unused
    options.c_cc[VTIME]=0;
    // At least on character before satisfy reading
    options.c_cc[VMIN]=0;

    tcsetattr(port->fd, TCSANOW, &options);
    return CSERIAL_ERROR_NON;
}

bool SerialPort_is_open(CSerialPort_t handle)
{
    if (handle == NULL)
    {
        return false;
    }
    Port_t *port = handle;
    return port->fd >= 0;
}

void SerialPort_close(CSerialPort_t handle)
{
    if (handle == NULL)
    {
        return;
    }
    Port_t *port = handle;
    close(port->fd);
    port->fd = -1;
}

size_t SerialPort_write(CSerialPort_t handle,const void *buffer,size_t len)
{
    if (handle == NULL)
    {
        return 0;
    }
    const Port_t *port = handle;
    const size_t bytes_written = write(port->fd,buffer,len);
    return bytes_written; 
}

size_t SerialPort_get_available(CSerialPort_t handle)
{
    if (handle == NULL)
    {
        return 0;
    }
    const Port_t *port = handle;
    int available=0;
    // Return number of pending bytes in the receiver
    ioctl(port->fd, FIONREAD, &available);
    return ((available >= 0) ? available : 0);
}

size_t SerialPort_read(CSerialPort_t handle, void *buffer,size_t len)
{
    if (handle == NULL)
    {
        return 0;
    }
    const Port_t *port = handle;
    const ssize_t count = read(port->fd,buffer,len);
    return ((count >= 0) ? count : 0);
}
