#include "lemlib/chassis/chassis.hpp"
#include "liblvgl/widgets/chart/lv_chart.h"
#include "pros/imu.hpp"
#include "pros/motor_group.hpp"
#include "pros/motors.hpp"
#include "pros/rotation.hpp"
#include "pros/misc.hpp"
#include "pros/adi.hpp"
#include "pros/misc.h"

#include "main.h"
#include "auton.hpp"
#include "control.hpp"
#include "pros/rtos.h"
#include "pros/rtos.hpp"
#include "robo_config.hpp"
#include "lemlib/api.hpp"
#include "api.h"
#include <future>


void loadd(bool mode, bool time){
  pros::delay(time);
  load.set_value(mode);
  chassis.waitUntilDone();
}

void armm(bool mode, bool time){
  pros::delay(time);
  load.set_value(mode);
  chassis.waitUntilDone();

}



void pid_test(){
 /*/ chassis.turnToHeading(90, 1000);
  pros::delay(2000);
  chassis.turnToHeading(0, 1000);*/

  chassis.moveToPoint(0, 20, 700);
  chassis.turnToPoint(20, 20, 700);

  chassis.moveToPoint(20, 20, 700);
  chassis.turnToPoint(20, 0, 700);

  chassis.moveToPoint(20, 0, 700);
  chassis.turnToPoint(0, 0, 700);

  chassis.moveToPoint(0, 0, 700);
  chassis.turnToPoint(0, 20, 700);



  pros::delay(20);


}

void left_7blocks(){

intake.set_value(true);
arm.set_value(true);
goal.set_value(true);

pros::delay(500);

chassis.setPose(-50,10,90);

    //*   CUM 3 BLOCKS   *//

gproll.move(-127);
chassis.turnToPoint(-25, 22, 700);
chassis.moveToPoint(-23, 22, 700, {true}, true);   
loadd(500, true);



    //*   CUM 2 BLOCKS   *//

chassis.moveToPose(-9, 50, 25 , 900, {.lead =0.1, .maxSpeed=50, .minSpeed = 0}, true);    
pros::delay(200);
load.set_value(false); //load
pros::delay(650);
load.set_value(true); //load
pros::delay(500);
chassis.waitUntilDone();

//chassis.moveToPose(-36, 35, 90, 900, {.forwards =false, .lead = 0.3, .maxSpeed = 100, .minSpeed=0 });

chassis.moveToPoint(-28, 39, 900, {false, 100, 0});
chassis.turnToPoint(-36, 46, 300, {true, AngularDirection::CW_CLOCKWISE });
chassis.moveToPose(-53, 53, 270, 1100, {.forwards =true, .lead = 0.4, .maxSpeed = 120, .minSpeed=0 });

      //* LOAD //
chassis.moveToPose(-72, 50, 270, 1400, {.forwards =true, .lead = 0.1, .maxSpeed = 110, .minSpeed=0 });
/*chassis.turnToPoint(-57,44, 500);
chassis.moveToPoint(-67,44, 1000, {true, 70, 0} ); // LOAD */
pros::delay(300);


    //*   LONG GOAL //
chassis.moveToPoint(-28,52, 1000, {false, 70}); 
pros::delay(200);
chassis.waitUntilDone();
arm.set_value(false);  

pros::delay(2500);
chassis.moveToPoint(-33, 52, 700, {true}, true);
armm(true, 0);

chassis.moveToPoint(-28, 52, 700);



/*
   //*   LOAD     //

chassis.turnToPoint(-37, 35, 700);
//chassis.moveToPoint(-46, 44,1000); 

chassis.moveToPose(-46, 44, -90, 1000, {true, 2, 0.1, 110, 60}, true);
pros::delay(500);
load.set_value(true); //load
chassis.waitUntilDone();

chassis.turnToPoint(-57,44, 500);
chassis.moveToPoint(-67,44, 1000, {true, 70, 0} ); // LOAD
pros::delay(1200);


    //*   LONG GOAL //
chassis.moveToPoint(-30,44, 500, {false, 70}); 
chassis.waitUntilDone();
arm.set_value(false);  */
 
pros::delay(5000);


}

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