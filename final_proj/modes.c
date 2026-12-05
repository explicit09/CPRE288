#include "modes.h"
#include "movement.h"
#include "scanner.h"
#include "clean.h"
#include "math.h"
#include "open_interface.h"
#include "adc.h"
#include "uart.h"
#include "music.h"
const int GO_MMf = 50;

const int GO_MM = 5;
int clicked = 0;
int degrees_to_turn = 0;
int clockwise = 0;
int second_scan_largest_index = 0;
int largest_object_index = 0;
char title[50];
char msg[100];

void scan_n_detect(void)
{
    scan_ir_ping();
    outlier_removal(ir_distance_cm);
    moving_average(ir_distance_cm);
    detect_objects(ir_distance_cm, ping_distance_cm, &detected_objects);
    print_scan("Cleaned data\n", ir_distance_cm);
    print_objects(&detected_objects);
}

void auto_move(oi_t *sensor_data)
{
    if (sensor_data->bumpLeft || sensor_data->bumpRight)
    {
        uart_sendStr("ohh ohh I bumped!!!!!!!!!!!!!!!");
        correction(sensor_data, 150);
        clicked -= 2;
    }

    largest_object_index = find_largest_object(&detected_objects);
    //point_to_largest_obj(detected_objects.angle[largest_object_index]);

    if (detected_objects.angle[largest_object_index] > 90)
    {
        turn_anticlockwise(sensor_data, (detected_objects.angle[largest_object_index] - 90));
    }
    
    if (detected_objects.angle[largest_object_index] < 90)
    {
        turn_clockwise(sensor_data, (90 - detected_objects.angle[largest_object_index]));
    }

    // clockwise = (detected_objects.angle[largest_object_index] < 90);
    // degrees_to_turn = 85 - detected_objects.angle[largest_object_index];
    // turn(sensor_data, fabs(degrees_to_turn), clockwise);
    move_forward(sensor_data, (detected_objects.distance_cm[largest_object_index] - 12) * 10);
    uart_sendChar('f');
    uart_sendChar('\n');
}



//-------------------------------------------------------------------------------------------------------
void manual_drive(oi_t *sensor_data, int letter)
{
    unsigned char rickrollNumNotes;
    unsigned char rickrollNotes[11] = { 53, 55, 48, 55, 57, 60, 58, 57, 53,55, 48 };
    unsigned char rickrollDuration[11] = { 48, 64, 16, 48, 48, 8, 8, 8, 48,64, 64 };



//    if (sensor_data->bumpLeft || sensor_data->bumpRight)
//    {
//        uart_sendStr("ohh ohh I bumped!!!!!!!!!!!!!!!\n");
//        if(sensor_data->bumpLeft) uart_sendStr("left bumper\n");
//        else if (sensor_data->bumpRight) uart_sendStr("right bumper\n");
//        else uart_sendStr("both bumpers\n");
//
//
//        //adding the Rickroll music
//        rickrollNumNotes = 11;
//        oi_loadSong(0, rickrollNumNotes, rickrollNotes, rickrollDuration);
//
//        correction(sensor_data, 150);
//        uart_sendStr("end\n");
//    }

    //if boundaries - color -DONE
    //if holes - cliff



    if (letter == 'w')
    {
        move_forward(sensor_data, GO_MMf);
        uart_sendStr("end\n");

    }
    else if (letter == 's')
    {
        move_backwards(sensor_data, GO_MMf);
        uart_sendStr("end\n");

    }
    else if (letter == 'a')
    {
        turn_anticlockwise(sensor_data, GO_MM);
        uart_sendStr("end\n");

    }
    else if (letter == 'd')
    {
        turn_clockwise(sensor_data, GO_MM);
        uart_sendStr("end\n");

    }
    // TODO
//    else if (letter == 'c')
//    {
//        clockwise = (detected_objects.angle[largest_object_index] < 90);
//        degrees_to_turn = 90 - detected_objects.angle[largest_object_index];
//        //turn(sensor_data, fabs(degrees_to_turn), clockwise);  TODO
//    }
    else if (letter == 'k')
    {
        correction(sensor_data, 150); // might actually be redundant since we have the auto correction at the start of the function
    }
    else if (letter == 'b') //move 90 right
    {
        turn_clockwise(sensor_data, 90);
        //uart_sendStr("move right 90 degrees\n");
        uart_sendStr("end\n");
    }
    else if (letter == 'c') //move 90 left
    {
        turn_anticlockwise(sensor_data, 90);
        //uart_sendStr("move left 90 degrees\n");
        uart_sendStr("end\n");
    }

    else if (letter == 'g') //move 180 right
    {
        turn_clockwise(sensor_data, 180);
        //uart_sendStr("move right 180 degrees\n");
        uart_sendStr("end\n");
    }

    else if (letter == 'f') //move 180 left
    {
        turn_anticlockwise(sensor_data, 180);
        //uart_sendStr("move left 180 degrees\n");
        uart_sendStr("end\n");
    }
  /*  else
    {
        oi_setWheels(0, 0);
    }*/
}

void scan_360(oi_t *sensor_data)
{
    scan_ir_ping();
    turn_anticlockwise(sensor_data, 180);
    second_scan_ir_ping();
    turn_anticlockwise(sensor_data, 180);
    TIMER1_TBMATCHR_R = 0xD300;
    outlier_removal(ir_distance_cm);
    moving_average(ir_distance_cm);
    detect_objects(ir_distance_cm, ping_distance_cm, &detected_objects);

    largest_object_index = find_largest_object(&detected_objects);
    
    if (detected_objects.angle[largest_object_index] > 90)
    {
        turn_clockwise(sensor_data, (detected_objects.angle[largest_object_index] - 90));
    }
    
    if (detected_objects.angle[largest_object_index] < 90)
    {
        turn_anticlockwise(sensor_data, (90 - detected_objects.angle[largest_object_index]));
    }

    print_scan_360("Cleaned data\n", ir_distance_cm);
    print_objects(&detected_objects);
}
