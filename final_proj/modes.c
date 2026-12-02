#include "modes.h"
#include "movement.h"
#include "scanner.h"
#include "clean.h"
#include "math.h"
#include "open_interface.h"
#include "adc.h"
#include "uart.h"

const int GO_MM = 15;
int clicked = 0;
int degrees_to_turn = 0;
int clockwise = 0;
int second_scan_smallest_index = 0;
int store_small_obect = 0;

void scan_n_detect(void)
{
    scan_ir_ping();
    outlier_removal(ir_distance_cm);
    moving_average(ir_distance_cm);
    detect_objects(ir_distance_cm, ping_distance_cm, &detected_objects);
}

void auto_move(oi_t *sensor_data)
{
    if (sensor_data->bumpLeft || sensor_data->bumpRight)
    {
        print_to_putty("ohh ohh I bumped!!!!!!!!!!!!!!!");
        correction(sensor_data, 150);
        clicked -= 2;
    }

    smallest_object_index = find_smallest(&detected_objects);
    //point_to_smallest_obj(detected_objects.angle[smallest_object_index]);

    if (detected_objects.angle[smallest_object_index] > 90)
    {
        turn_anticlockwise(sensor_data, (detected_objects.angle[smallest_object_index] - 90));
    }
    
    if (detected_objects.angle[smallest_object_index] < 90)
    {
        turn_clockwise(sensor_data, (90 - detected_objects.angle[smallest_object_index]));
    }

    // clockwise = (detected_objects.angle[smallest_object_index] < 90);
    // degrees_to_turn = 85 - detected_objects.angle[smallest_object_index];
    // turn(sensor_data, fabs(degrees_to_turn), clockwise);
    drive_mm(sensor_data, (detected_objects.distance_cm[smallest_object_index] - 12) * 10);
    uart_sendChar('f');
    uart_sendChar('\n');
}

void manual_drive(oi_t *sensor_data, int letter)
{
    if (sensor_data->bumpLeft || sensor_data->bumpRight)
    {
        print_to_putty("ohh ohh I bumped!!!!!!!!!!!!!!!");
        correction(sensor_data, 150);
    }

    if (letter == 'w')
    {
        drive_mm(sensor_data, GO_MM);
    }
    else if (letter == 's')
    {
        drive_mm(sensor_data, -GO_MM);
    }
    else if (letter == 'a')
    {
        turn(sensor_data, 90, 0);
    }
    else if (letter == 'd')
    {
        turn(sensor_data, 90, 1);
    }
    else if (letter == 'c')
    {
        clockwise = (detected_objects.angle[smallest_object_index] < 90);
        degrees_to_turn = 90 - detected_objects.angle[smallest_object_index];
        turn(sensor_data, fabs(degrees_to_turn), clockwise);
    }
    else if (letter == 'k')
    {
        correction(sensor_data, 150); // might actually be redundant since we have the auto correction at the start of the function
    }
    else
    {
        oi_setWheels(0, 0);
    }
}

void scan_360(oi_t *sensor_data)
{
    scan_ir_ping();
    turn(sensor_data, 180, 1);
    second_scan_ir_ping();
    outlier_removal(ir_distance_cm);
    moving_average(ir_distance_cm);
    detect_objects(ir_distance_cm, ping_distance_cm, &detected_objects);

    smallest_object_index = find_smallest(&detected_objects);
    
    if (detected_objects.angle[smallest_object_index] < detected_objects.angle[second_scan_smallest_index])
    {
        point_to_smallest_obj(smallest_object_index);
    }
    else
    {
        point_to_smallest_obj(second_scan_smallest_index);
    }
}
