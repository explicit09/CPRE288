#include "common.h"
#include "movement.h"
#include "stdio.h"
#include "math.h"
#include "functions.h"
#include "clean.h"
#include "init.h"
#include "scanner.h"
#include "modes.h"
#include "adc.h"
#include "uart.h"
//#include "music.h"


int main(void)
{
    init();

    oi_t *sensor_data = oi_alloc();
    oi_init(sensor_data);

    volatile int letter;

    while (1)
    {
        letter = uart_receive();

        if (letter == 'p')
        {
            scan_360(sensor_data);
        }
        else if (letter == 'l')
        {
            scan_n_detect();
        }
        else
        {
            manual_drive(sensor_data, letter);
        }

    }
    return 0;

}
