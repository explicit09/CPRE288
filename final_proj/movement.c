/*#include "movement.h"
#include "stdbool.h"
#include "uart.h"
#include "functions.h"

const double SPEED = 100.0;

bool bumped(oi_t *sensor)
{
    return sensor->bumpLeft || sensor->bumpRight;
}
*/
#include "functions.h"
#include "movement.h"
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "uart.h"
#include "Timer.h"
#include <inc/tm4c123gh6pm.h>
#include "lcd.h"
#include "open_interface.h"
#include "music.h"
int r = 0;

unsigned char rockNumNotes = 14;
unsigned char rockNotes[14] = { 31, 35, 41, 48, 56, 63, 67, 74, 81, 89, 97, 106, 115, 125 };
unsigned char rockDuration[14] = { 16, 14, 12, 10, 8, 8, 6, 6, 5, 4, 4, 3, 2, 2 };


void cliff(oi_t *sensor_data){
    int left, right, front_right, front_left;
    char text1[100];
    char text2[100];
    left = sensor_data->cliffLeftSignal;
        right = sensor_data->cliffRightSignal;
        front_left = sensor_data->cliffFrontLeftSignal;
        front_right = sensor_data->cliffFrontRightSignal;

        if (left < 150 || right < 150 || front_left < 150 || front_right < 150) //black -> edges of the hole
        {
            uart_sendStr("detected a hole\n");
            sprintf(text1, "front left: %d, front right: %d left: %d right: %d\n", front_left, front_right, left, right);
            uart_sendStr(text1);

            if(left < 150) uart_sendStr("hole to left\n");
            if(right < 150) uart_sendStr("hole to right\n");
            if(front_left < 150) uart_sendStr("hole to the front left\n");
            if(front_right < 150) uart_sendStr("hole to the front right\n");

            oi_setWheels(0, 0);
            r = 1;
        }

        if (left > 2580 || right > 2580 || front_left > 2580 || front_right > 2580  ) //white detection (outer boundary)
        {
            uart_sendStr("hit outer boundry\n");
            sprintf(text1, "front left: %d, front right: %d left: %d right: %d\n", front_left, front_right, left, right);
            uart_sendStr(text1);

            if(left > 2580) uart_sendStr("boundary to left\n");
            if(right > 2580) uart_sendStr("boundary to right\n");
            if(front_left  > 2580) uart_sendStr("boundary to the front left\n");
            if(front_right  > 2580) uart_sendStr("boundary to the front right\n");

            oi_setWheels(0, 0);
            r = 1;
        }


}/*



void move_forward(oi_t *sensor, double distance)
{
    double sum = 0.0;
    oi_setWheels(SPEED, SPEED); // move forward; at SPEED mm/s

    while (!bumped(sensor) && (sum < distance) && r == 0)
    {
        oi_update(sensor);
        sum += sensor->distance;
        cliff(sensor);
    }
    r = 0;

    oi_setWheels(0, 0); // stop
}

void move_backward(oi_t *sensor, double distance)
{
    double sum = 0.0;
    oi_setWheels(-SPEED, -SPEED); // move BACKWARD; at SPEED mm/s

    while ((fabs(sum) < distance)) //changed
    {
        oi_update(sensor);
        sum += sensor->distance;
    }

    oi_setWheels(0, 0); // stop
}

void turn_clockwise(oi_t *sensor, int degrees)
{
    double deg = 0;
    oi_setWheels(-SPEED + 20, SPEED); // -80, 100

    while (deg < degrees) 
    {
        oi_update(sensor);
        deg += fabs(sensor->angle);
    }
    oi_setWheels(0, 0); // stop
}

void turn_anticlockwise(oi_t *sensor, int degrees)
{
    double deg = 0;
    oi_setWheels(SPEED - 20, -SPEED); // 80, -100

    while (deg < degrees) 
    {
        oi_update(sensor);
        deg += fabs(sensor->angle);
    }
    oi_setWheels(0, 0); // stop
}

//correction function will need to be corrected to match final ground logic
*/


void correction(oi_t *sensor, int turn_distance)
{
    if (sensor->bumpLeft)
    {

        //making rocks falling sound
        unsigned char rockNumNotes = 14;
        unsigned char rockNotes[14] = { 31, 35, 41, 48, 56, 63, 67, 74, 81, 89,
                                        97, 106, 115, 125 };
        unsigned char rockDuration[14] = { 16, 14, 12, 10, 8, 8, 6, 6, 5, 4, 4,
                                           3, 2, 2 };
        oi_loadSong(3, rockNumNotes, rockNotes, rockDuration);
        oi_play_song(3); 
        //move_backwards(sensor, 15);
        //turn_clockwise(sensor, 90);
        // move_forward(sensor, turn_distance);
        //turn_anticlockwise(sensor, 90);


    }
    else
    {
        //making rocks falling sound
        unsigned char rockNumNotes = 14;
        unsigned char rockNotes[14] = { 31, 35, 41, 48, 56, 63, 67, 74, 81, 89,
                                        97, 106, 115, 125 };
        unsigned char rockDuration[14] = { 16, 14, 12, 10, 8, 8, 6, 6, 5, 4, 4,
                                           3, 2, 2 };
        oi_loadSong(3, rockNumNotes, rockNotes, rockDuration);
        oi_play_song(3);

        // move_backwards(sensor, 15); //changed this to +150
        //turn_anticlockwise(sensor, 90);
       // move_forward(sensor, turn_distance);
       // turn_clockwise(sensor, 90);
    }
}

void move_backwards(oi_t *sensor, int centimeters){
    //oi_setMotorCalibration(0.95, 1.0);
    double sum = 0;
    oi_setWheels(-100, -100); // move forward; full speed
    while (fabs(sum) < centimeters) {
        oi_update(sensor);
        sum += sensor->distance;
    }
    oi_setWheels(0, 0); // stop
}
void move_forward1(oi_t *sensor, int centimeters){
    //oi_setMotorCalibration(1,1.0);
    double sum = 0;
    oi_setWheels(100,90);
    while(sum < centimeters){
    oi_update(sensor);
    sum += sensor->distance;
    }
    oi_setWheels(0, 0);
}


void turn_clockwise(oi_t *sensor, int degrees){
    //oi_setMotorCalibration(1.00, 1.0);
    double sum = 0;
    oi_setWheels(-50, 50);
    while (fabs(sum) <= (fabs(degrees))) {
        oi_update(sensor);
        sum += sensor->angle;
    }
    oi_setWheels(0, 0); // stop
}

void turn_anticlockwise(oi_t *sensor, int degrees){
    double sum = 0;
    oi_setWheels(50, -50);
    while (sum < (degrees)) {
        oi_update(sensor);
        sum += sensor->angle;
    }
    oi_setWheels(0, 0); // stop
}
void move_forward(oi_t *sensor, int centimeters){
    oi_setMotorCalibration(1.0, 1.0);
    double sum = 0;
    oi_setWheels(100, 100); // move forward; full speed
    while (sum < centimeters && r ==0) {
        oi_update(sensor);
        if(sensor->bumpLeft){
            oi_loadSong(3, rockNumNotes, rockNotes, rockDuration);
            oi_play_song(3);

//            move_backwards(sensor,75);
//            turn_clockwise(sensor,86);
//            move_forward1(sensor,100);
//            turn_anticlockwise(sensor,86);
            uart_sendStr("hit an object with the left bumper\n");
            oi_setWheels(0, 0);

            return;

        }else if(sensor->bumpRight){
            oi_loadSong(3, rockNumNotes, rockNotes, rockDuration);
            oi_play_song(3);

            //move_backwards(sensor,75);
//            turn_anticlockwise(sensor,86);
//            move_forward1(sensor,100);
//            turn_clockwise(sensor,86);
            uart_sendStr("hit an object with the right bumper\n");

            oi_setWheels(0, 0);
            return;

        }else if(sensor->bumpLeft && sensor->bumpRight){
            //move_backwards(sensor,75);
//            turn_clockwise(sensor,86);
//            move_forward1(sensor,100);
//             turn_anticlockwise(sensor,86);
             uart_sendStr("hit an object with both bumpers\n");

             oi_setWheels(0, 0);
        }
        cliff(sensor);
        sum += sensor->distance;
    }
    r = 0;
    oi_setWheels(0, 0); // stop
}
void object(){
    oi_t *sensor_data = oi_alloc();
        oi_init(sensor_data);

        oi_update(sensor_data);
        // get current state of all sensors
        int i = 0;
        int x;

        while (i< 1970){
            oi_setWheels(100, 100);
                    oi_update(sensor_data);
                    i += sensor_data->distance;
                    x = i;
            if (sensor_data->bumpLeft && sensor_data->bumpRight) {
                     // both triggered - pick a direction
                     move_backwards(sensor_data, 75);
                     turn_clockwise(sensor_data, 83);
                     move_forward(sensor_data, 100);
                     turn_anticlockwise(sensor_data, 83);
                     i = x -150;//offsets the going back 15 cm
            }
                     else if (sensor_data->bumpLeft) {
            move_backwards(sensor_data, 150);
              turn_clockwise(sensor_data, 82);
              move_forward(sensor_data, 250);
              turn_anticlockwise(sensor_data, 83);
              i = x - 150;


        }
        else if (sensor_data->bumpRight) {
                          move_backwards(sensor_data, 150);
                          turn_anticlockwise(sensor_data, 83);
                            move_forward(sensor_data, 250);
                            turn_clockwise(sensor_data, 83);
                            i = x - 150;


              }



        }

        oi_setWheels(0, 0);
       oi_free(sensor_data);
       return;
}
void square() {
    oi_t *sensor_data = oi_alloc();
        oi_init(sensor_data);
        int i;
       for( i=0; i< 4; i++){
       move_forward(sensor_data, 500);
       turn_clockwise(sensor_data, 80);

       }
       oi_free(sensor_data);
}

