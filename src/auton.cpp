#include "lemlib/chassis/chassis.hpp"
#include "liblvgl/widgets/chart/lv_chart.h"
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
#include "control.hpp"
#include "pros/rtos.h"
#include "pros/rtos.hpp"
#include "robo_config.hpp"
#include "lemlib/api.hpp"
#include "api.h"
#include <future>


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

void left_9blocks(){

intake.set_value(true);
arm.set_value(true);
goal.set_value(true);

pros::delay(500);

chassis.setPose(-50,10,90);

    //*   CUM 3 BLOCKS   *//

gproll.move(-127);
chassis.turnToPoint(-25, 22, 700);
chassis.moveToPoint(-23, 22, 700, {true}, true);   
loadd(true, 500);



    //*   CUM 2 BLOCKS   *//

chassis.moveToPose(-9, 50, 25 , 900, {.lead =0.1, .maxSpeed=50, .minSpeed = 0}, true);    
pros::delay(200);
load.set_value(false); //load
pros::delay(650);
load.set_value(true); //load
pros::delay(500);
chassis.waitUntilDone();

/*chassis.moveToPose(-36, 35, 270, 900, {.forwards =false, .lead = 0.3, .maxSpeed = 100, .minSpeed=0 });

chassis.moveToPoint(-28, 39, 900, {false, 100, 0}); 
chassis.turnToPoint(-36, 46, 300, {true, AngularDirection::CW_CLOCKWISE }); */
chassis.moveToPoint(-18, 26, 700, {false, 100, 0}); 
chassis.moveToPose(-71, 47.5, 270, 2200, {.forwards =true, .lead = 0.2, .maxSpeed = 120, .minSpeed=0 }); 

      //* LOAD //
//chassis.moveToPose(-72, 50, 270, 1400, {.forwards =true, .lead = 0.1, .maxSpeed = 110, .minSpeed=0 });
/*chassis.turnToPoint(-57,44, 500);
chassis.moveToPoint(-67,44, 1000, {true, 70, 0} ); // LOAD */
pros::delay(300);


    //*   LONG GOAL //
chassis.moveToPoint(-28,49, 1000, {false, 70}); 
pros::delay(200);
chassis.waitUntilDone();
arm.set_value(false);  

pros::delay(2500);
chassis.moveToPoint(-33, 52, 500, {true}, true);
armm(true, 20);
chassis.moveToPoint(-28, 52, 500);
chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);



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
 

}


void left_up(){

  intake.set_value(true);
arm.set_value(true);
goal.set_value(true);

pros::delay(500);

chassis.setPose(-46,15,0);

    //*   CUM 3 BLOCKS   *//

gproll.move(-127);
chassis.moveToPose(-67, 42, 270, 2500, {.lead = 0.6, .maxSpeed = 100, .minSpeed = 50 });
loadd(true, 300);

/*
        //* LONG GOAL //
chassis.moveToPoint(-27,25, 400, {false, 70, 0, 0}); 
chassis.moveToPose(-40, 40, 270, 600, {.forwards =false, .lead = 0.1, .maxSpeed = 60, .minSpeed=0 }); 
chassis.moveToPoint(-15,43, 900, {false, 100}); 
pros::delay(200);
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