#pragma once

#include "lemlib/chassis/chassis.hpp"
#include "pros/imu.hpp"
#include "pros/motor_group.hpp"
#include "pros/motors.hpp"
#include "pros/rotation.hpp"
#include "pros/misc.hpp"
#include "pros/adi.hpp"
#include "pros/misc.h"
#include "pros/optical.hpp"

#include "main.h"
#include "auton.hpp"
#include "pros/rtos.h"
#include "pros/rtos.h"
#include "robo_config.hpp"
#include "lemlib/api.hpp"
#include "api.h"






extern void pid_test();
extern void left_9blocks();
extern void right_9blocks();
extern void left_up();
extern void right_down();
extern void left_7blocks();
extern void right_7blocks();
extern void awp();

extern void colorTask();



extern void loadd();
extern void armm();
extern void goall();
extern void pre_auton_piston();

extern void opticheck();

extern void odomtestt();




