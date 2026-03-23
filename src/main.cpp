#include "lemlib/chassis/chassis.hpp"
#include "pros/imu.hpp"
#include "pros/motor_group.hpp"
#include "pros/motors.h"
#include "pros/motors.hpp"
#include "pros/rotation.hpp"
#include "pros/misc.hpp"
#include "pros/adi.hpp"
#include "pros/misc.h"
#include "main.h"
#include "auton.hpp"
#include "pros/rtos.hpp"
#include "robo_config.hpp"
#include "control.hpp"
#include "lemlib/api.hpp"
#include "api.h"
#include "pros/optical.hpp"




/*
 * A callback function for LLEMU's center button.
 *
 * When this callback is fired, it will toggle line 2 of the LCD text between
 * "I was pressed!" and nothing.
 */
void on_center_button() {
	static bool pressed = false;
	pressed = !pressed;
	if (pressed) {
		pros::lcd::set_text(2, "I was pressed!");
	} else {
		pros::lcd::clear_line(2);
	}
}

/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */
void initialize() {
	
	pros::lcd::initialize(); // initialize brain screen
    //calibrate_pe();
    chassis.calibrate();
    pros::delay(20);
    controller.rumble(".");


}

/**
 * Runs while the robot is in the disabled state of Field Management System or
 * the VEX Competition Switch, following either autonomous or opcontrol. When
 * the robot is enabled, this task will exit.
 */

 


 

void disabled() {
/*
/*
    control_screen();
    brain_screen();



    while(true) {
        if(controller.get_digital(pros::E_CONTROLLER_DIGITAL_UP)) {
            selection = (selection + 3) % 4;
            control_screen();
            pros::delay(300);
        }
        if(controller.get_digital(pros::E_CONTROLLER_DIGITAL_DOWN)) {
            selection = (selection + 1) % 4;
            control_screen();;
            pros::delay(300);
        }
        if(controller.get_digital(pros::E_CONTROLLER_DIGITAL_A)) {
            autonSelection = selection;
            controller.clear();
            controller.print(0, 0, "Da chon: %d", autonSelection);
            pros::lcd::print(2, "Da chon: %d", autonSelection);
            pros::delay(2000);
            controller.clear();
            break;
        }
        pros::delay(100);
    }
*/

}

/**
 * Runs after initialize(), and before autonomous when connected to the Field
 * Management System or the VEX Competition Switch. This is intended for
 * competition-specific initialization routines, such as an autonomous selector
 * on the LCD.
 *
 * This task will exit when the robot is enabled and autonomous or opcontrol
 * starts.
 */
void competition_initialize() {}

/**
 * Runs the user autonomous code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the autonomous
 * mode. Alternatively, this function may be called in initialize or opcontrol
 * for non-competition testing purposes.
 *
 * If the robot is disabled or communications is lost, the autonomous task
 * will be stopped. Re-enabling the robot will restart the task, not re-start it
 * from where it left off.
 */
void autonomous() {
/** 
 if(autonSelection == 0) {
        // Code Left
    } else if(autonSelection == 1) {
        // Code Right
    } else if(autonSelection == 2) {
        // Code Skills
    } else if(autonSelection == 3) {
        // Code Defensive
    }
    controller.clear();
    controller.print(0, 0, "Good luck Driver"); */
}

void opcontrol() {

    intake.set_value(true);
    chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);

	int n;
    bool lastL2=false;

    int i;
    bool lastDown = false;

    int ii;
    bool lastRight=false;

    int iiii = 0;
    bool lastY = true;
 // controller
    // loop to continuously update motors
    while (true) {
        chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
        // get joystick positions
        int leftY = controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
        int rightX = controller.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);
        // move the chassis with curvature drive
        chassis.arcade(leftY, rightX, true, 0.5);
        // delay to save resources
        pros::delay(10);
        controller.print(1, 0, "theta: %2.f", chassis.getPose().theta);
		//button

		
    //! MOTOR GROUP //!
     /** 
        + R2 - vào blocks 
        + R1 - ra blocks
        + L1 - upper mid
        + B - lowwer mid */

    if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_R2)){
      gproll.move(-127);
    } else if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_R1)) {
      gproll.move(127);
    } else if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_L1)){
      gproll.move(74);
    } else  if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_B)) {
      gproll.move(-53);
    } else {
      gproll.move(0);
    }
    

    //! ARM - L2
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

    //! INDEXER - DOWN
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

    //! LOAD - RIGHT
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

    //! DESCORE MID - Y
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
        
    //! TEST CODE
	if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_UP)) {
			
        //controller.print("Error: %f \n", chassis.getError());
		right_7blocks();
		
		}
    }

}