#pragma once
#include "functions.h"
#include "open_interface.h"
#include "adc.h"
#include "uart.h"

object_data detected_objects;
float ir_distance_cm[181];
float ping_distance_cm[181];
extern int clicked;
extern int clockwise;
extern int smallest_object_index;
extern int degrees_to_turn;

void autonomous(oi_t *sensor_data);
void manual_drive(oi_t *sensor_data,int letter);
void scan_360(oi_t *sensor_data);
void auto_move(oi_t *sensor_data);
void scan_n_detect(void);
