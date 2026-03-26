
#pragma once
#include "main.h"
#include "lemlib/api.hpp"
#include "api.h"
#include "pros/imu.hpp"
#include "pros/motors.hpp"
#include "pros/rotation.hpp"
#include "pros/adi.hpp"
#include "lemlib/chassis/chassis.hpp"
#include "pros/rtos.h"


extern int  autonSelection;
extern bool autonConfirmed;
extern lv_obj_t* btnMatrix;
extern lv_obj_t* selectedLabel;
extern const char* autonNames[];

void calibrate_pe();
void auton_selector_controller();
void motorgr_con();
void intake_con();
void arm_con();
void goal_con();
void load_con();

