#pragma once
#include "lemlib/chassis/chassis.hpp"
#include "lemlib/chassis/trackingWheel.hpp"
#include "main.h"
#include "lemlib/api.hpp"
#include "api.h"
#include "pros/adi.hpp"
#include "pros/distance.hpp"
#include "pros/imu.hpp"
#include "pros/misc.hpp"
#include "pros/motor_group.hpp"
#include "pros/motors.hpp"
#include "pros/optical.hpp"
#include "pros/rotation.hpp"
#include "pros/rtos.h"


//chasiss
extern pros::Controller controller;
extern pros::MotorGroup leftMotors;
extern pros::MotorGroup rightMotors;

//sensor
extern pros::Rotation verticalEnc;
extern pros::Imu imu;
extern pros::Optical opti;

//intake
extern pros::Motor downn;
extern pros::Motor upp;

//distance
extern pros::Distance dis_x;
extern pros::Distance dis_yr;
extern pros::Distance dis_yl;

//digital out
extern pros::adi::DigitalOut arm;
extern pros::adi::DigitalOut intake;
extern pros::adi::DigitalOut goal;
extern pros::adi::DigitalOut load;
extern pros::adi::DigitalOut descore;

extern lemlib::Chassis chassis;