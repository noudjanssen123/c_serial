#include "serial.h"
#include <stdlib.h>
#include <fcntl.h>    /* file open flags and open() */
#include <termios.h>
#include <unistd.h>

typedef struct {
    int fd;
} SerialPortImp;

SerialPort OpenSerialPort(SerialParams *params)
{
    SerialPortImp *port = malloc(sizeof(SerialPortImp));

    port->fd = open(params->port, O_RDWR | O_NOCTTY);
    if (port->fd == -1)
    {
        free(port);
        return NULL;
    }

    struct termios settings;
    tcgetattr(port->fd,&settings);
    settings.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG); // Enable NON CANONICAL Mode for Serial Port Comm
    settings.c_iflag &= ~(IXON | IXOFF | IXANY);         // Turn OFF software based flow control (XON/XOFF).

    settings.c_cflag |=  CREAD | CLOCAL;         // Turn ON  the receiver of the serial port (CREAD)
    settings.c_cflag &= ~CRTSCTS;                // Turn OFF Hardware based flow control RTS/CTS

    // setup parity
    switch (params->parity)
    {
    case PARITY_NONE:
        settings.c_cflag &= ~PARENB;  // No parity
        break;
    case PARITY_EVEN:
        settings.c_cflag |=  PARENB;  // Enable parity
        settings.c_cflag &= ~PARODD;  // Use even parity
        break;
    case PARITY_ODD:
        settings.c_cflag |=  PARENB;  // Enable parity
        settings.c_cflag |=  PARODD;  // Use odd parity
        break;
    default:
        break;
    }

    switch (params->stopbits)
    {
    case STOPBITS_1:
        settings.c_cflag &= ~CSTOPB;
        break;

    case STOPBITS_2:
        settings.c_cflag |= CSTOPB;
        break;
    }

    settings.c_cflag &= ~CSIZE;       

    switch (params->datasize)
    {
    case DATASIZE_5: settings.c_cflag |= CS5; break;
    case DATASIZE_6: settings.c_cflag |= CS6; break;
    case DATASIZE_7: settings.c_cflag |= CS7; break;
    case DATASIZE_8: settings.c_cflag |= CS8; break;
    default: settings.c_cflag |= CS8;
    }

    settings.c_cc[VMIN]  = 0; // Minimal character to read
    settings.c_cc[VTIME] = 0; // Timeout

    cfsetispeed(&settings,params->baud);
    cfsetospeed(&settings,params->baud);

    tcsetattr(port->fd,TCSANOW,&settings);

    return port;
}

void CloseSerialPort(SerialPort port)
{
    if (port != NULL)
    {
        SerialPortImp *pPort = port;
        close(pPort->fd);
    }
    free(port);
}

void WriteToSerialPort(SerialPort port,const uint8_t *pBuff, size_t len)
{
    if (port != NULL)
    {
        SerialPortImp *pPort = port;
        write(pPort->fd,pBuff,len);
    }
}

size_t ReadFromSerialPort(SerialPort port,uint8_t *pBuff, size_t len)
{
    if (port != NULL)
    {
        SerialPortImp *pPort = port;
        ssize_t rxLen = read(pPort->fd,pBuff,len);
        if (len > 0)
        {
            return len;
        }
    }
    return 0;
}