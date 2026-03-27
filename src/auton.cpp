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
#include "pros/optical.hpp"

#include "main.h"
#include "auton.hpp"
#include "control.hpp"
#include "pros/rtos.h"
#include "pros/rtos.hpp"
#include "robo_config.hpp"
#include "lemlib/api.hpp"
#include "api.h"
#include <future>
void pid_test(){}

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
      if (205 < hue && hue < 220) {
        gproll.move(127);
        pros::delay(1000);
        gproll.move(-127);
      }
    
    pros::delay(3);
  } 
}

void pre_auton_piston(){
    intake.set_value(true);
    arm.set_value(true);
    goal.set_value(true);
}




void left_9blocks(){

pre_auton_piston();
pros::Task color_checker(colorTask);

chassis.setPose(-50,10,90);

    //*   CUM 3 BLOCKS   *//

gproll.move(-127);
chassis.turnToPoint(-25, 22, 700); //* remove turn
chassis.moveToPoint(-23, 22, 700, {true}, true);   
loadd(true, 500);



    //*   CUM 2 BLOCKS   *//

chassis.moveToPose(-10, 50, 15 , 900, {.lead =0.1, .maxSpeed=50, .minSpeed = 0}, true);    
pros::delay(200);
load.set_value(false); //load
pros::delay(650);
load.set_value(true); //load
pros::delay(500);
chassis.waitUntilDone();

      //* LOAD //

chassis.moveToPoint(-18, 26, 700, {false, 100, 0}); 
chassis.moveToPose(-75, 45, 270, 2800, {.forwards =true, .lead = 0.2, .maxSpeed = 120, .minSpeed=60 }); 
pros::delay(300);


    //*   LONG GOAL //
//checkcolor = true;

chassis.moveToPoint(-28,45, 1400, {false, 70}); 
//pros::delay(200);
chassis.waitUntilDone();
arm.set_value(false);  
load.set_value(false);
pros::delay(2000);
gproll.move(0);

chassis.moveToPoint(-38, 45, 500, {true}, true);
armm(true, 20);
chassis.moveToPoint(-28, 45, 500, {false});
chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);


 

}


void left_up(){

pre_auton_piston();

pros::Task color_checker(colorTask);
chassis.setPose(-46,15,0);

gproll.move(-127);

        //* LOAD // 
chassis.moveToPoint(-48, 38, 700);
loadd(true, 300); 
chassis.moveToPose(-63, 43, 270, 1200, {.horizontalDrift = 2, .lead = 0, .maxSpeed=70, .minSpeed=40, });
pros::delay(500);

        //* LONG GOAL //
//checkcolor = true;

chassis.moveToPoint(-20,45, 1000, {false, 70, 30}); //LOAD
loadd(false, 50);
chassis.waitUntilDone();
arm.set_value(false);  
pros::delay(800);
armm(true, 400);

        //* CUM 3 BLOCKS //

chassis.moveToPose(-22, 20, 135, 1100, {.horizontalDrift = 2, .lead = 0, .maxSpeed = 90, .minSpeed = 40 }, true);
loadd(true, 700);
chassis.turnToPoint(-27, 30,400);
chassis.moveToPose(-6, 5, 305, 1100, {.forwards = false,  .lead = 0, .maxSpeed = 60, .minSpeed = 20}, true);
goall(false, 1200);
pros::delay(900);
loadd(false, 50);

       //* DESCORE //
chassis.moveToPose(-33, 41, 270, 1500, {.horizontalDrift = 2, .lead = 0.1, .maxSpeed = 70, .minSpeed = 40 });
gproll.move(0);
armm(false, 800);
chassis.moveToPose(-8, 39, 270, 1800, {.forwards = false, .lead = 0, .maxSpeed = 70, .minSpeed = 0 });
chassis.moveToPose(-12, 39, 300, 1800, {.forwards = true, .lead = 0, .maxSpeed = 70, .minSpeed = 0 });

pros::delay(5000);



}


void left_7blocks(){

pre_auton_piston();
pros::Task color_checker(colorTask);

chassis.setPose(-50,10,90);

    //* CUM 3 BLOCKS  //
gproll.move(-127);
chassis.turnToPoint(-24, 22, 700);
chassis.moveToPoint(-23, 22, 700);                                                    
loadd(true, 500);

    //*  LOAD  // 
chassis.moveToPose(-78,42, 270, 2400, {true, 2, 0.1, 120, 50} );
pros::delay(500);

    //* LONG GOAL  //
//checkcolor = true;

chassis.moveToPoint(-28,43.5, 1200, {false, 70}); 
pros::delay(200);
chassis.waitUntilDone();
arm.set_value(false);
load.set_value(false);
pros::delay(1400);

    //*  DESCORE  //
chassis.moveToPose(-50,32, 280, 1500, {.forwards=true, .maxSpeed = 120, .minSpeed = 40}); 
gproll.move(0);
chassis.moveToPose(-16, 35, 260, 1500, {.forwards=false, .lead=0, .maxSpeed=100, .minSpeed= 40});
//chassis.moveToPose(-17, 35, 290, 1500, {.forwards=true, .lead=0, .maxSpeed=100, .minSpeed= 40});
chassis.turnToHeading(290, 500);
chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);

}



void right_9blocks(){

pre_auton_piston();

pros::Task color_checker(colorTask);

chassis.setPose(-50,-10,90);

    //*   CUM 3 BLOCKS   *//

gproll.move(-127);
chassis.turnToPoint(-23, -22, 700);
chassis.moveToPoint(-21, -22, 700, {true}, true);   
loadd(true, 500);


    //*   CUM 2 BLOCKS   *// quá vạch

chassis.moveToPose(-7, -50, 195 , 900, {.lead =0.1, .maxSpeed=50, .minSpeed = 0}, true);    
pros::delay(200);
load.set_value(false); //load
pros::delay(650);
load.set_value(true); //load
pros::delay(500);
chassis.waitUntilDone();

      //* LOAD // skibidi load

chassis.moveToPoint(-18, -24, 700, {false, 100, 0}); 
chassis.moveToPose(-71, -52, 270, 2300, {.forwards =true, .lead = 0.2, .maxSpeed = 120, .minSpeed=0 }); 
pros::delay(300);


    //*   LONG GOAL //
//checkcolor = true;

chassis.moveToPoint(-23,-48, 1400, {false, 70}); 
//pros::delay(200);
chassis.waitUntilDone();
arm.set_value(false);  

pros::delay(2000);
chassis.moveToPoint(-38, -48, 500, {true}, true);
gproll.move(0);
armm(true, 20);
chassis.moveToPoint(-28, -48, 500, {false});
chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);

}




void right_7blocks(){

pre_auton_piston();

pros::Task color_checker(colorTask);
chassis.setPose(-50,-10,90);

    //* CUM 3 BLOCKS  //
gproll.move(-127);
chassis.turnToPoint(-24, -22, 700);
chassis.moveToPoint(-23, -22, 700);                                                    
loadd(true, 500);

    //*  LOAD  // 
chassis.moveToPose(-71,-46, 270, 2400, {true, 2, 0.1, 80, 0} );
pros::delay(500);

    //* LONG GOAL  //
//checkcolor = true;

chassis.moveToPoint(-30,-45, 1200, {false, 70}); 
pros::delay(200);
chassis.waitUntilDone();
arm.set_value(false);
pros::delay(1600);
//chassis.setPose(-30, -45, 270);


    //*  DESCORE  //
//chassis.moveToPoint(-40,-45, 1000, {true, 70}); 
//chassis.turnToHeading(85, 500); 
chassis.moveToPose(-50, -58.5, 280, 1500, {true, 2, 0.1, 120, 40});
gproll.move(0);
chassis.moveToPose(-13, -56, 270, 1500, {.forwards =false, .lead = 0, .maxSpeed = 80, .minSpeed=0});
//chassis.moveToPose(-13, -56, 290, 1500, {.forwards = true, .lead = 0, .maxSpeed = 80, .minSpeed=0});
chassis.turnToHeading(290, 500);
chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);


}



void right_down(){

pre_auton_piston();

pros::Task color_checker(colorTask);
chassis.setPose(-46,-15,180);

gproll.move(-127);

        //* LOAD // 
chassis.moveToPoint(-48, -38, 700);
loadd(true, 300); 
chassis.moveToPose(-63, -44, 270, 1100, {.horizontalDrift = 2, .lead = 0, .maxSpeed=80, .minSpeed=40, });
pros::delay(500);

        //* LONG GOAL //
//checkcolor = true;

chassis.moveToPoint(-20,-45, 1000, {false, 60, 0}); 
loadd(false, 50);
chassis.waitUntilDone();
arm.set_value(false);  
pros::delay(800);
armm(true, 400);

        //* CUM 3 BLOCKS //

chassis.moveToPose(-23, -21, 30, 1500, {.horizontalDrift = 2, .lead = 0.1, .maxSpeed = 120, .minSpeed = 0 }, true);
//loadd(true, 1100);
//chassis.turnToPoint(-11, -11,400);
//pros::delay(300);
chassis.moveToPoint(-12, -7, 900);
gproll.move(0);
//chassis.moveToPose(-8, -8, 30, 1000, {.forwards = true,  .lead = 0, .maxSpeed = 60, .minSpeed = 20}, true);
//loadd(false, 50);
intakee(false, 1000);
chassis.waitUntilDone();
gproll.move(80);
pros::delay(1200);


       //* DESCORE //
chassis.moveToPose(-36, -40, 90, 1500, {.forwards= false,.horizontalDrift = 2, .lead = 0.1, .maxSpeed = 120, .minSpeed = 40 });
gproll.move(0);
armm(false, 800);
chassis.moveToPose(-15, -38, 88, 1800, {.forwards = true, .lead = 0, .maxSpeed = 120, .minSpeed = 40 });
chassis.turnToHeading(60, 700, {.maxSpeed=100, .minSpeed=40});

pros::delay(5000);



}


void opticheck(){
     gproll.move(-127);
    pros::Task color_checker(colorTask);
    //checkcolor = true;
    pros::delay(15000);

}