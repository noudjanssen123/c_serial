

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "serial.h"

int main(int argc, char const *argv[])
{
    if (argc < 3)
    {
        printf("example <port> <msg>\n");
        return 1;
    }

    SerialParams params = DEFAULT_SERIAL_PARAMS;
    params.port = (char *)argv[1];

    SerialPort *port = OpenSerialPort(&params);
    if (port == NULL)
    {
        printf("Failed to open: %s\n",params.port);
        return 1;
    }

    printf("Writing: %s\n",argv[2]);


    char *pBuff = malloc(strlen(argv[2]) + 2); 
    sprintf(pBuff,"%s\n\r",argv[2]);
    WriteToSerialPort(port,pBuff,strlen(pBuff));

    free(pBuff);
    uint8_t response[255];
    size_t responseLen = ReadFromSerialPort(port,response,sizeof(response));

    CloseSerialPort(port);
    return 0;
}
