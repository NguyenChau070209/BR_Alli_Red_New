
#include "control.hpp"
#include "lemlib/chassis/chassis.hpp"
#include "pros/imu.hpp"
#include "pros/motor_group.hpp"
#include "pros/motors.hpp"
#include "pros/rotation.hpp"
#include "pros/misc.hpp"
#include "pros/adi.hpp"
//#include "pros/misc.h"

#include "main.h"
#include "auton.hpp"
#include "robo_config.hpp"
#include "lemlib/api.hpp"
#include "api.h"


//CONTROLLER - driving

/** 
 + R2 - vào blocks 
 + R1 - ra blocks
 + L1 - upper mid
 + B - lowwer mid
*/
void motorgr_con(){

    if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_R2)){
      gproll.move(127);
    } else if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_R1)) {
      gproll.move(-127);
    } else if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_L1)){
      gproll.move(74);
    } else  if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_B)) {
      gproll.move(-53);
    }
     /*else {
      gproll.move(0);
    }*/
}


// ARM - L2
int n;
bool lastL2=false;

void arm_con(){
    bool currentL2 = controller.get_digital(pros::E_CONTROLLER_DIGITAL_L2);
    if (currentL2 && !lastL2) {
        n++;   
    }
    lastL2 = currentL2;
    if (n % 2 == 0) {
      arm.set_value(false);
    } else {
      arm.set_value(true);       
    }
}

//INDEXER - DOWN
int i;
bool lastDown = false;

void goal_con(){
    bool currentDown = controller.get_digital(pros::E_CONTROLLER_DIGITAL_DOWN);
    if (currentDown && !lastDown) {
        i++;   // tăng trạng thái
    }
    lastDown = currentDown;
    if (i % 2 == 0) {
     goal.set_value(false);
     
    } else {
     goal.set_value(true);   
         
    }
}

//LOAD - RIGHT
int ii;
bool lastRight=false;

void load_con(){
    bool currentRight = controller.get_digital(pros::E_CONTROLLER_DIGITAL_RIGHT);
    if (currentRight && !lastRight) {
        ii++;   
    }
    lastRight = currentRight;
    if (ii % 2 == 0) {
      load.set_value(false);
    } else {
      load.set_value(true);       
    }
}

//INTAKE - Y
int iiii;
bool lastY = false;
void intake_con(){
    bool currentY = controller.get_digital(pros::E_CONTROLLER_DIGITAL_Y);
    if (currentY && !lastY) {
        iiii++;   // tăng trạng thái
    }
    lastY = currentY;
    if (iiii % 2 == 0) {
     descore.set_value(false);
     //rolldown.setVelocity(50, percent);
    } else {
     descore.set_value(true);  
     //rolldown.setVelocity(100, percent);         
    }

}






void calibrate_pe(){

        // Hiển thị trạng thái calibrate trên Brain và Controller
    pros::lcd::print(0, "Dang calibrate IMU...");
    controller.print(0, 0, "Calibrating IMU...");

    imu.reset();
    while(imu.is_calibrating()) {
        pros::delay(100);
    }

    // Sau khi calibrate xong
    controller.rumble("..");
    pros::lcd::print(1, "Calibrate done");
    controller.print(1, 0, "Calibrate done");
    pros::delay(2000);

    // Xóa để quay về hiển thị mặc định
    pros::lcd::clear();
    controller.clear();

}

int autonSelection = -1;
int selection = 0;

void control_screen(){

    controller.clear();
    controller.print(0, 0, "Chon Auton");
    if(selection == 0) controller.print(1, 0, "> Left");
    if(selection == 1) controller.print(1, 0, "> Right");
    if(selection == 2) controller.print(1, 0, "> Skills");
    if(selection == 3) controller.print(1, 0, "> Defensive");
    controller.print(2, 0, "Up/Down doi, A chon");

}

void brain_screen(){

    pros::lcd::clear();
    pros::lcd::print(0, "Chon Auton tren Brain:");
    pros::lcd::print(1, "0=Left, 1=Right, 2=Skills, 3=Defensive");
    
}