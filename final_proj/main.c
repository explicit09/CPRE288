#include "common.h"
#include "init.h"
#include "modes.h"

int main(void)
{
    init();

    oi_t *sensor_data = oi_alloc();
    oi_init(sensor_data);

    volatile int letter;

    while (1)
    {
        letter = uart_receive();
        uart_sendChar(letter);

        if (letter == 'p')
        {
            scan_360(sensor_data);
        }
        else if (letter == 'm')
        {
            scan_n_detect(); //SCAN 180
        }
        else
        {
            manual_drive(sensor_data, letter);
        }

    }
    return 0;

}
