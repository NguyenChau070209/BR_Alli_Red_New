#include "lemlib/chassis/chassis.hpp"
#include "lemlib/chassis/trackingWheel.hpp"
#include "pros/distance.hpp"
#include "pros/imu.hpp"
#include "pros/motor_group.hpp"
#include "pros/motors.hpp"
#include "pros/optical.hpp"
#include "pros/rotation.hpp"
#include "pros/misc.hpp"
#include "pros/adi.hpp"
#include "pros/misc.h"

#include "main.h"
#include "auton.hpp"
#include "robo_config.hpp"
#include "lemlib/api.hpp"
#include "api.h"




// controller
pros::Controller controller(pros::E_CONTROLLER_MASTER); 


// motor groups
pros::MotorGroup leftMotors({-11, -12, -13},pros::MotorGearset::blue); // left motor group - ports 3 (reversed), 4, 5 (reversed)
pros::MotorGroup rightMotors({14, 15, 16}, pros::MotorGearset::blue); // right motor group - ports 6, 7, 9 (reversed)

// drivetrain settings
lemlib::Drivetrain drivetrain(&leftMotors, // left motor group
                              &rightMotors, // right motor group
                              13.58, // 34.5cm track width
                              lemlib::Omniwheel::NEW_325, // using new 3.25" omnis
                              600, // drivetrain rpm is 360
                              2 // horizontal drift is 2. If we had traction wheels, it would have been 8
);


//intake
  pros::Motor downn(-17, pros::MotorGearset::blue);
  pros::Motor upp(18, pros::MotorGearset::blue);
// Optical port 10
pros::Optical opti(10);

// Inertial Sensor on port 19
pros::Imu imu(19);


//distance 
pros::Distance dis_x(8);
pros::Distance dis_yl(7);
pros::Distance dis_yr(9);

//Rotation on port 20
pros::Rotation verticalEnc(-20);

lemlib::TrackingWheel vertical(&verticalEnc, lemlib::Omniwheel::NEW_2, -0.19685);




// lateral motion controller
lemlib::ControllerSettings linearController(
    6,      // kP
    0,   // kI
    10,      // kD
    3,        // anti-windup
    1,        // small error range (in)
    50,       // small error timeout (ms)
    3,        // large error range (in)
    300,      // large error timeout (ms)
    20        // max acceleration (slew)
);

// angular motion controller
lemlib::ControllerSettings angularController(
    1.39, // proportional gain (kP)
    0, // integral gain (kI)
    14, // derivative gain (kD)
    3, // anti windups
    1, // small error range, in degrees
    100, // small error range timeout, in milliseconds
    3, // large error range, in degrees
    350, // large error range timeout, in milliseconds
    3 // maximum acceleration (slew)
);





// sensors for odometry
lemlib::OdomSensors sensors(&vertical, // vertical tracking wheel
                            nullptr, // vertical tracking wheel 2, set to nullptr as we don't have a second one
                            nullptr, // horizontal tracking wheel
                            nullptr, // horizontal tracking wheel 2, set to nullptr as we don't have a second one
                            &imu // inertial sensor
);


// input curve for throttle input during driver control
lemlib::ExpoDriveCurve throttleCurve(0, // joystick deadband out of 127
                                     0, // minimum output where drivetrain will move out of 127
                                     0 // expo curve gain
);

// input curve for steer input during driver control
lemlib::ExpoDriveCurve steerCurve(0, // joystick deadband out of 127
                                  0, // minimum output where drivetrain will move out of 127
                                  0 // expo curve gain
);



// create the chassis
lemlib::Chassis chassis(drivetrain, // drivetrain settings
                        linearController, // lateral PID settings
                        angularController, // angular PID settings
                        sensors, // odometry sensors
                        &throttleCurve, 
                        &steerCurve
);


// digitalout 
pros::adi::DigitalOut arm('F');
pros::adi::DigitalOut intake('G');
pros::adi::DigitalOut goal('E');
pros::adi::DigitalOut load('D');
pros::adi::DigitalOut descore('H');