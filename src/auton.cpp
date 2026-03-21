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

gproll.move(-127);

        //* LOAD // 
chassis.moveToPoint(-48, 38, 700);
loadd(true, 300); 
chassis.moveToPose(-63, 43, 270, 1200, {.horizontalDrift = 2, .lead = 0, .maxSpeed=70, .minSpeed=40, });
pros::delay(500);

        //* LONG GOAL //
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
armm(false, 800);
chassis.moveToPose(-6, 39, 270, 1800, {.forwards = false, .lead = 0, .maxSpeed = 70, .minSpeed = 0 });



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


void left_7blocks(){

intake.set_value(true);
arm.set_value(true);
goal.set_value(true);

pros::delay(500);

/*chassis.setPose(-50,10,90);

    //*   CUM 3 BLOCKS   //

gproll.move(-127);
chassis.turnToPoint(-25, 22, 700);
chassis.moveToPoint(-23, 22, 700);   
loadd(true, 500);

    //*   LOAD     //

//chassis.turnToPoint(-37, 35, 700);

chassis.moveToPose(-56, 44, 270, 1500, {true, 2, 0.1, 70, 30});
/*
chassis.turnToPoint(-57,44, 500);
 // LOAD /
 //chassis.moveToPoint(-68,43, 1800, {true, 50, 20} );
 chassis.moveToPose(-70, 45, 270, 1500, {true, 2, 0, 70, 30});

pros::delay(500);


    //*   LONG GOAL //
chassis.moveToPoint(-22,44, 700, {false, 70}); 
chassis.waitUntilDone();
arm.set_value(false); 

pros::delay(1500);

chassis.moveToPose(-48, 33, 270, 1000, {.horizontalDrift = 2, .lead = 0.2, .maxSpeed = 80, .minSpeed = 30});
chassis.turnToHeading(280, 800);
chassis.moveToPose(-20, 32, 270, 1500, {.forwards= false, .horizontalDrift = 2, .lead = 0, .maxSpeed = 80, .minSpeed = 50});

chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);
pros::delay(5000); */


chassis.setPose(-50,10,90);

gproll.move(-127);
chassis.turnToPoint(-24, 22, 700);
chassis.moveToPoint(-23, 22, 700);                                                    
loadd(true, 500);

//chassis.turnToPoint(-37, 35, 500);
//chassis.moveToPoint(-40, 35, 500, {.maxSpeed = 90, .minSpeed =50, .earlyExitRange = 3}); 
//load.set_value(true);
//chassis.turnToPoint(-57,44, 700);
chassis.moveToPose(-78,42, 270, 2400, {true, 2, 0.1, 120, 50} );

pros::delay(500);

chassis.moveToPoint(-28,45, 1200, {false, 70}); 
pros::delay(200);
chassis.waitUntilDone();
arm.set_value(false);
pros::delay(1400);
chassis.moveToPoint(-50,46, 1000, {true, 100}); 
chassis.moveToPose(-10, 62, 70, 1500, {true, 2, 0.1, 90, 30});
chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);


}






