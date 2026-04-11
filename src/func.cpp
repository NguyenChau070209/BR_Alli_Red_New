#include "lemlib/chassis/chassis.hpp"
#include "lemlib/chassis/trackingWheel.hpp"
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
#include "func.hpp"


void loadd(bool mode, int time){
  pros::delay(time);
  load.set_value(mode);
  chassis.waitUntilDone();
}

void armm(bool mode, int time){
  pros::delay(time);
  arm.set_value(mode);
  chassis.waitUntilDone();
}

void goall(bool mode, int time){
  pros::delay(time);
  goal.set_value(mode);
  chassis.waitUntilDone();
}

void intakee(bool mode, int time){
  pros::delay(time);
  intake.set_value(mode);
  chassis.waitUntilDone();
}



bool checkcolor = true;
void colorTask() {
    pros::delay(1700); // chờ 1.7s trước
    opti.set_led_pwm(100);
    opti.set_integration_time(50);
    
    while (checkcolor) {
        double hue = opti.get_hue();
        if (hue > 205 && hue < 220) {
            gproll(127, 127);
            pros::delay(400);
            gproll(-127, -127);
        }
        pros::delay(3);
    }
}


void pre_auton_piston(bool iintake, bool aarm, bool ggoal){
    intake.set_value(iintake);
    arm.set_value(aarm);
    goal.set_value(ggoal);
}




void driveFortime(int speed, int ms, float heading, float kP = 1.5) {
    float targetHeading = heading;
    
    int elapsed = 0;
    const int dt = 10;
    
    while (elapsed < ms) {
        // Dùng odom heading thay vì IMU thô
        float currentHeading = chassis.getPose().theta;
        float error = targetHeading - currentHeading;
        
        if (error > 180) error -= 360;
        if (error < -180) error += 360;
        
        float correction = kP * error;
        
        int left  = std::clamp((int)(speed + correction), -127, 127);
        int right = std::clamp((int)(speed - correction), -127, 127);
        
        leftMotors.move(left);
        rightMotors.move(right);
        
        pros::delay(dt);
        elapsed += dt;
    }
    
    leftMotors.move(0);
    rightMotors.move(0);
}


void gproll(int down, int up){
  downn.move(down);
  upp.move(up);
}