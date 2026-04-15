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
    opti.set_integration_time(50);
    
    while (checkcolor) {
        double hue = opti.get_hue();
        if (hue > 205 && hue < 220) {
            gproll(127, 127);
            pros::delay(1000);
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

/*
void reset_y(double coe_y) { // wall_y truyền vào là 72 hoặc -72
    double theta = chassis.getPose().theta;
    double d_y = dis_y.get_distance() / 25.4;
    //double offset_physical = 4.0; 

    // Khoảng cách hình chiếu dọc
    double dis_y = (d_y + 4) * fabs(sin(theta * M_PI / 180.0));

    double final_y;
    if (coe_y > 0) { // Nếu reset theo tường trên (Y = 72)
        final_y = 72.0 - dis_y;
    } else { // Nếu reset theo tường dưới (Y = -72)
        final_y = -72.0 + dis_y;
    }

    chassis.setPose(chassis.getPose().x, final_y, theta);
}

void reset_x(double coe_x) { // wall_x truyền vào là 72 hoặc -72
    double theta = chassis.getPose().theta;
    double d_x = dis_x.get_distance() / 25.4;
    //double offset_physical = 4.33;

    // QUAN TRỌNG: Trục X phải dùng SIN nếu 0 độ là hướng lên trên (Y+)
    // Hoặc nếu cảm biến X của bạn lắp vuông góc với Y
    double dis_x = (d_x + 4.33) * fabs(cos(theta * M_PI / 180.0)); 
    // ^ Lưu ý: Nếu bot đứng 0 độ mà X đo vào tường bên hông, phải dùng fabs(sin(theta...))

    double final_x;
    if (coe_x > 0) {
        final_x = 72.0 - dis_x;
    } else {
        final_x = -72.0 + dis_x;
    }

    chassis.setPose(final_x, chassis.getPose().y, theta);
} */


/*
 void odomReset(double coe_x, double coe_y){
    double theta = chassis.getPose().theta;
    double a = theta;

    double d_x = dis_x.get_distance()/25.4;
    double d_y = dis_y.get_distance()/25.4;

    double y;
    double x;
    

    //he so x
    double dis_x_offset = ((d_x + 4.33)* fabs(sin(a*M_PI/180.0)));
    x = coe_x*(70 - dis_x_offset);

    //he so y
    double dis_y_offset = ((d_y+4)* fabs(sin(a*M_PI/180.0)));
    y = coe_y*(70 - dis_y_offset);
    chassis.waitUntilDone();
    chassis.setPose(x, y, theta);

    controller.print(1, 0, "X:%.1f Y:%.1f T:%.1f", chassis.getPose().x, chassis.getPose().y, chassis.getPose().theta);

    } */

void odomReset(){
    
    double theta = chassis.getPose().theta;
    double a = theta;

    double d_x = dis_x.get_distance()/25.4;
    double d_y = dis_y.get_distance()/25.4;

    //controller.print(0, 0, "dx:%.1f dy:%.1f", d_x, d_y);
    //pros::delay(2000); // đợi 2s để đọc kịp

    double dis_x_offset = ((d_x+4.33) * fabs(sin(a * M_PI / 180.0)));
    double dis_y_offset = ((d_y + 4) * fabs(sin(a * M_PI / 180.0)));

    // tự xác định coe dựa vào tọa độ hiện tại
    double coe_x = (chassis.getPose().x >= 0) ? 1 : -1;
    double coe_y = (chassis.getPose().y >= 0) ? 1 : -1;

    double x = coe_x * (70 - dis_x_offset);
    double y = coe_y * (70 - dis_y_offset);

    chassis.setPose(x, y, theta);
    controller.print(1, 0, "X:%.1f Y:%.1f T:%.1f", chassis.getPose().x, chassis.getPose().y, chassis.getPose().theta);
}