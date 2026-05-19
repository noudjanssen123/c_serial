#include "cserial.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#include <signal.h>

static volatile bool running = true;
void sigint_cb(int signal)
{
    (void)signal;
    running = false;
}

void echo_loop(CSerialPort_t port)
{
    uint8_t buffer[1048];

    size_t totalEchoed = 0;

    while (running)
    {
        const size_t read = SerialPort_read(port,buffer,sizeof(buffer));
        if (read)
        {
            totalEchoed += read;
            printf("Echoing %zu bytes (total = %zu)\n",read,totalEchoed);
            SerialPort_write(port,buffer,read);
        }
    }
}

int main(int argc, char const *argv[])
{
    if (argc != 2)
    {
        printf("%s <port>\n",argv[0]);
        return -1;
    }

    signal(SIGINT,sigint_cb);

    CSerialPort_t port = SerialPort_create();

    CSerialConfig_t config = PortConfig_INIT_DEFAULT;
    config.baudrate = 115200;
    config.device = argv[1];

    CSerialError_t err = SerialPort_open(port,&config);
    if (err == CSERIAL_ERROR_NON)
    {
        printf("Opened port: %s\n",config.device);
        echo_loop(port);
    }
    else
    {
        printf("Failed to open port: %s\n",config.device);
    }

    printf("Closing port: %s\n",config.device);
    SerialPort_close(port);
    return 0;
}
