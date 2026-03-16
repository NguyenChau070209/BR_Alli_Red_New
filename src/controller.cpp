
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