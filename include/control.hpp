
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


void calibrate_pe();
void control_screen();
void brain_screen();

extern int selection;
extern int autonSelection;
extern int autonSelection;
extern bool autonConfirmed;
extern lv_obj_t* btnMatrix;
extern lv_obj_t* selectedLabel;

extern void motorgr_con();
extern void intake_con();
extern void arm_con();
extern void goal_con();
extern void load_con();

// Trong control.hpp
extern int autonSelection;
extern lv_obj_t* selectedLabel;
extern const char* autonNames[];

extern void auton_selector_controller();

