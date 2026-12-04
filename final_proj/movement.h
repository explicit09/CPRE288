/*#ifndef MOVEMENT_H_
#define MOVEMENT_H_

#include "open_interface.h"
#include "uart.h"
#include "functions.h"
void cliff(oi_t *sensor_data);
void move_forward(oi_t *sensor, double distance); 
void move_backward(oi_t *sensor, double distance);
void turn_clockwise(oi_t *sensor, int degrees);
void turn_anticlockwise(oi_t *sensor, int degrees);

void correction(oi_t *sensor, int turn_distance);


#endif 8*//* MOVEMENT_H_ */
#ifndef MOVEMENT_H_
#define MOVEMENT_H_
#include "open_interface.h"
void cliff(oi_t *sensor_data);
void move_forward1(oi_t *sensor, int centimeters);

 void turn_clockwise(oi_t *sensor, int degrees);

 void turn_anticlockwise(oi_t *sensor, int degrees);
 void move_backwards(oi_t *sensor, int centimeters);
 void move_forward(oi_t *sensor, int centimeters);
 void object();
 void square();
 void correction(oi_t *sensor, int turn_distance);
#endif
