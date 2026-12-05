#include "common.h"
#include "init.h"
#include "modes.h"
#include "servo.h"


int main(void){
    init();

    oi_t *sensor_data = oi_alloc();
    oi_init(sensor_data);

    volatile int letter;

    while (1)
    {
        letter = uart_receive();
        //uart_sendChar(letter);
        uart_sendStr("\n");

        if (letter == 'p')
        {
            scan_360(sensor_data);
            //uart_sendStr("scanned 360\n");
            uart_sendStr("end\n");
        }
        else if (letter == 'm')
        {
            scan_n_detect(); //SCAN 180
            //uart_sendStr("scanned 180\n");
            uart_sendStr("end\n");

        }

        else if (letter == 'r') //to turn the servo to the biggest obj = 90 deg
        {
            servo_move(90);
            //uart_sendStr("point the servo to biggest object\n");
            uart_sendStr("end\n");
        }

//        else if (letter == 'b') //to stop whatever the bot is doing
//        {
//
//        }



        else
        {
            manual_drive(sensor_data, letter);
            //adding the snedchar back
           // uart_sendChar('f');
            //uart_sendChar('\n');
        }

    }
    return 0;

}
