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
#include "pros/rtos.hpp"
#include "robo_config.hpp"
#include "lemlib/api.hpp"
#include "api.h"
#include <cmath>
#include <math.h>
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
  opti.set_led_pwm(100);
  opti.set_integration_time(50); // đặt 1 lần ở đây
 
   while (checkcolor) {
      double hue = opti.get_hue();
      if (205< hue && hue < 220) {
        gproll(127, 127);
        pros::delay(1500);
        gproll(-127, -127);
      }
    
    pros::delay(10);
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




/*

void reset_y(double coe_y){

  double theta = chassis.getPose().theta;
  double d_y = dis_y.get_distance()/25.4;
  double y;
  double a = theta;


  double dis_y_offset = ((d_y + 4)* fabs(sin(a*M_PI/180.0))) ;

  y = coe_y*(70 - dis_y_offset);

  chassis.setPose(chassis.getPose().x, y, theta);
} 


void reset_x(double coe_x){

  double theta = chassis.getPose().theta;
  double d_x = dis_x.get_distance()/25.4;
  double x;
  double a = theta;
  


  double dis_x_offset = (d_x* fabs(sin(a*M_PI/180.0))) ;//+ 4.33;

  x = coe_x*(70 - dis_x_offset);

  chassis.setPose(x, chassis.getPose().y, theta);
  
} */
  

void leftReset(){
    
    double theta = chassis.getPose().theta;
    double a = theta;

    double d_x = dis_x.get_distance()/25.4;
    double d_yl = dis_yl.get_distance()/25.4;


    double dis_x_offset = ((d_x+4.33) * fabs(sin(a * M_PI / 180.0)));
    double dis_yl_offset = ((d_yl + 4) * fabs(sin(a * M_PI / 180.0)));

    // tự xác định coe dựa vào tọa độ hiện tại
    double coe_x = (chassis.getPose().x >= 0) ? 1 : -1;
    double coe_yl = (chassis.getPose().y >= 0) ? 1 : -1;

    double x = coe_x * (70 - dis_x_offset);
    double yl = coe_yl * (70 - dis_yl_offset);

    chassis.setPose(x, yl, theta);
    controller.print(1, 0, "X:%.1f Y:%.1f T:%.1f", chassis.getPose().x, chassis.getPose().y, chassis.getPose().theta);

    pros::delay(100);

}






void rightReset(){
    
    double theta = chassis.getPose().theta;
    double a = theta;

    double d_x = dis_x.get_distance()/25.4;
    double d_yr = dis_yr.get_distance()/25.4;

    //controller.print(0, 0, "dx:%.1f dy:%.1f", d_x, d_y);
    //pros::delay(2000); // đợi 2s để đọc kịp

    double dis_x_offset = ((d_x + 4.33) * fabs(sin(a * M_PI / 180.0)));
    double dis_yr_offset = ((d_yr + 4) * fabs(sin(a * M_PI / 180.0)));

    // tự xác định coe dựa vào tọa độ hiện tại
    double coe_x = (chassis.getPose().x >= 0) ? 1 : -1;
    double coe_yr = (chassis.getPose().y >= 0) ? 1 : -1;

    double x = coe_x * (70 - dis_x_offset);
    double yr = coe_yr * (70 - dis_yr_offset);

    chassis.setPose(x, yr, theta);
    controller.print(1, 0, "X:%.1f Y:%.1f T:%.1f", chassis.getPose().x, chassis.getPose().y, chassis.getPose().theta);

    pros::delay(100);

}