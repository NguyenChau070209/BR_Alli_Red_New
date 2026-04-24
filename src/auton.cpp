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
#include "pros/rtos.h"
#include "pros/rtos.hpp"
#include "robo_config.hpp"
#include "lemlib/api.hpp"
#include "api.h"
#include <future>
#include "func.hpp"
void pid_test(){}




void left_9blocks(){

pre_auton_piston(true, true, true);
pros::Task color_checker(colorTask);


chassis.setPose(-50,10,90);

    //*   CUM 3 BLOCKS   *//

gproll(-127,-127);
/*chassis.turnToPoint(-25, 22, 700); //* remove turn
chassis.moveToPoint(-23, 22, 700, {true}, true);   
loadd(true, 500);*/


chassis.moveToPose(-21, 22, 100, 1200, {true, 2, 0.05 , 100, 20}, true);
loadd(true, 850);



    //*   CUM 2 BLOCKS   *//

chassis.moveToPose(-10, 36, 350 , 600, {.lead =0.1, .maxSpeed=90, .minSpeed = 0}, true);
loadd(false, 70);   

chassis.moveToPose(-6, 53, 355 , 600, {.lead =0, .maxSpeed=90, .minSpeed = 0}, true);    

//pros::delay(90);
//load.set_value(false); //load
pros::delay(550);
load.set_value(true); //load
pros::delay(500);
chassis.waitUntilDone();

      //* LOAD //

chassis.moveToPoint(-18, 26, 700, {false, 100, 0}); 
chassis.moveToPose(-65, 44.5, 270, 2000, {.forwards =true, .lead = 0.2, .maxSpeed = 120, .minSpeed=40 }); 
pros::delay(900);
chassis.waitUntilDone();
rightReset();

chassis.moveToPose(-70, chassis.getPose().y, 270, 800, {.horizontalDrift = 2, .lead = 0, .maxSpeed=100, .minSpeed=50, });

    //*   LONG GOAL //
//checkcolor = true;

chassis.moveToPoint(-20, 47.5, 1400, {false, 100,  80}); 
//pros::delay(200);
chassis.waitUntilDone();
arm.set_value(false);  
load.set_value(false);
//pros::delay(2000);
driveFortime(-100, 2100, 270, 1.5);
gproll(0,0);
chassis.waitUntilDone();
rightReset();


chassis.moveToPoint(-38, chassis.getPose().y, 500, {true}, true);
armm(true, 50);
chassis.moveToPoint(-28, chassis.getPose().y, 500, {false, 120, 70});
//driveFortime(-100, 500, 270, 1.5);
chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);
pros::delay(4300);
chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);



}


/*void left_7blocks(){

pre_auton_piston(true, true, true);
pros::Task color_checker(colorTask);

chassis.setPose(-50,10,90);

    //* CUM 3 BLOCKS  //
gproll(-127,-127);


//chassis.turnToPoint(-24, 22, 700);
//chassis.moveToPoint(-23, 22, 700);                                                    
//loadd(true, 500); 

chassis.moveToPose(-21, 22, 100, 1200, {true, 2, 0.05 , 100, 20}, true);

loadd(true, 850);

    //*  LOAD  // 

chassis.moveToPose(-60, 42.2, 270, 1900, {.forwards =true, .lead = 0.2, .maxSpeed = 120, .minSpeed=30 }); 
chassis.waitUntilDone();
rightReset();

chassis.moveToPose(-70, chassis.getPose().y, 270, 900, {.horizontalDrift = 2, .lead = 0, .maxSpeed=100, .minSpeed=65, });
pros::delay(200);
    //* LONG GOAL  //
//checkcolor = true;
chassis.waitUntilDone();
rightReset();
chassis.moveToPoint(-20,chassis.getPose().y, 1200, {false, 100}); 
pros::delay(200);
chassis.waitUntilDone();
arm.set_value(false);
load.set_value(false);
driveFortime(-100, 1400, 270, 1.5);
//pros::delay(1400);
chassis.waitUntilDone();
rightReset();

    //*  DESCORE  //
chassis.moveToPose(-50,37, 270, 1500, {.forwards=true, .maxSpeed = 120, .minSpeed = 40}); 
gproll(0,0);
chassis.moveToPose(-12, 41.5, 280, 1200, {.forwards=false, .lead=0, .maxSpeed=100, .minSpeed= 40});
//chassis.moveToPose(-17, 35, 290, 1500, {.forwards=true, .lead=0, .maxSpeed=100, .minSpeed= 40});
chassis.turnToHeading(0, 500);
chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);
pros::delay(4300);
chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);

} */


void left_7blocks(){
pre_auton_piston(true, true, true);
pros::Task color_checker(colorTask);
chassis.setPose(-50,10,90);

gproll(-127, -127);

chassis.moveToPose(-21, 22, 100, 1200, {true, 2, 0.05 , 127, 20}, true);

loadd(true, 850);

   //*  LOAD  // 

chassis.moveToPose(-65, 42.2, 270, 1900, {.forwards =true, .lead = 0.1, .maxSpeed = 127, .minSpeed=0 }); 
chassis.waitUntilDone();
rightReset();

chassis.moveToPose(-66, chassis.getPose().y, 270, 900, {.horizontalDrift = 2, .lead = 0, .maxSpeed=100, .minSpeed=65, });
pros::delay(200);

    //* LONG GOAL  //
//checkcolor = true;
chassis.waitUntilDone();
rightReset();
chassis.moveToPoint(-27,chassis.getPose().y, 1000, {false, 127, 30}); 
pros::delay(200);
chassis.waitUntilDone();
arm.set_value(false);
load.set_value(false);
driveFortime(-100, 1400, 270, 1.5);
//pros::delay(1400);
chassis.setPose(-27, 48, chassis.getPose().theta);
chassis.waitUntilDone();
rightReset();

    //*  DESCORE  //
chassis.moveToPose(-50,37, 270, 1500, {.forwards=true, .maxSpeed = 127, .minSpeed = 70}); 
gproll(0,0);
chassis.moveToPose(-12, 41.5, 280, 1200, {.forwards=false, .lead=0, .maxSpeed=127, .minSpeed= 70});
chassis.turnToHeading(0, 500); // bi gat nguoc lai ~~
chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);
pros::delay(4300);
chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);

}

/*void right_9blocks(){

pre_auton_piston(true, true, true);

pros::Task color_checker(colorTask);

chassis.setPose(-50,-10,90);

    //*   CUM 3 BLOCKS   //

gproll(-127,-127);
//chassis.turnToPoint(-23, -22, 700);
//chassis.moveToPoint(-21, -22, 700, {true}, true);   
//loadd(true, 500);
chassis.moveToPose(-21, -22, 100, 1200, {true, 2, 0.05 , 100, 20}, true);

loadd(true, 850);


    //*   CUM 2 BLOCKS   // quá vạch

chassis.moveToPose(-10, -36, 190 , 600, {.lead =0.1, .maxSpeed=90, .minSpeed = 0}, true);
loadd(false, 70);   

chassis.moveToPose(-6, -53, 185 , 600, {.lead =0, .maxSpeed=90, .minSpeed = 0}, true);    

//pros::delay(90);
//load.set_value(false); //load
pros::delay(550);   
load.set_value(true); //load
pros::delay(500);
chassis.waitUntilDone();

      //* LOAD // skibidi load

chassis.moveToPoint(-18, -24, 700, {false, 100, 0}); 
chassis.moveToPose(-65, -47.5, 270, 2000, {.forwards =true, .lead = 0.2, .maxSpeed = 120, .minSpeed=30 }); 
pros::delay(900);
chassis.waitUntilDone();
leftReset();

chassis.moveToPose(-69.8, chassis.getPose().y, 270, 1000, {.horizontalDrift = 2, .lead = 0, .maxSpeed=70, .minSpeed=40, });

    //*   LONG GOAL //
//checkcolor = true;

chassis.moveToPoint(-20, -47.5, 1400, {false, 100,  10});  
//pros::delay(200);
chassis.waitUntilDone();
arm.set_value(false);  
//pros::delay(2000);
driveFortime(-100, 2100, 270, 1.5);


//chassis.moveToPoint(-38, -50, 500, {true}, true);
gproll(0,0);
chassis.waitUntilDone();
leftReset();
chassis.moveToPoint(-38, chassis.getPose().y, 500, {true, .90,70 }, true);
armm(true, 50);
chassis.moveToPoint(-28, chassis.getPose().y, 500, {false, 120, 90}); 
//driveFortime(-100, 500, 270, 1.5);
chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);
pros::delay(4300);
chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);

}*/




void right_9blocks(){

pre_auton_piston(true, true, true);

pros::Task color_checker(colorTask);

chassis.setPose(-50,-10,90);

    //*   CUM 3 BLOCKS   //

gproll(-127,-127);
//chassis.turnToPoint(-23, -22, 700);
//chassis.moveToPoint(-21, -22, 700, {true}, true);   
//loadd(true, 500);
chassis.moveToPose(-21, -22, 100, 1200, {true, 2, 0.05 , 127, 20}, true);

loadd(true, 850);


    //*   CUM 2 BLOCKS   // quá vạch

chassis.moveToPose(-10, -36, 190 , 600, {.lead =0.1, .maxSpeed=120, .minSpeed = 0}, true);
loadd(false, 70);   

chassis.moveToPose(-6, -53, 185 , 600, {.lead =0, .maxSpeed=110, .minSpeed = 0}, true);    

//pros::delay(90);
//load.set_value(false); //load
pros::delay(550);   
load.set_value(true); //load
pros::delay(500);
chassis.waitUntilDone();

      //* LOAD // skibidi load

chassis.moveToPoint(-18, -24, 700, {false, 120, 0}); 
chassis.moveToPose(-65, -47.5, 270, 2000, {.forwards =true, .lead = 0.2, .maxSpeed = 120, .minSpeed=30 }); 
pros::delay(900);
chassis.waitUntilDone();
leftReset();

chassis.moveToPose(-69.8, chassis.getPose().y, 270, 1000, {.horizontalDrift = 2, .lead = 0, .maxSpeed=90, .minSpeed=0, });

    //*   LONG GOAL //
//checkcolor = true;

chassis.moveToPoint(-27, -47.5, 1400, {false, 127,  30});  
//pros::delay(200);
chassis.waitUntilDone();
arm.set_value(false);  
//pros::delay(2000);
driveFortime(-100, 2100, 270, 1.5);


//chassis.moveToPoint(-38, -50, 500, {true}, true);
gproll(0,0);
chassis.waitUntilDone();
leftReset();
chassis.moveToPoint(-38, chassis.getPose().y, 500, {true, .120,70 }, true);
armm(true, 50);
chassis.moveToPoint(-28, chassis.getPose().y, 500, {false, 120, 90}); 
//driveFortime(-100, 500, 270, 1.5);
chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);
pros::delay(4300);
chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);

}





/*void left_up(){

pre_auton_piston(true, true, true);

pros::Task color_checker(colorTask);
chassis.setPose(-46,15,0);
//odomReset();
gproll(-127,-127);

        //* LOAD // 

chassis.moveToPose(-48, 45.5, 270, 1200, {.horizontalDrift = 2, .lead = 0, .maxSpeed=100, .minSpeed=40, }, true);
loadd(true, 300); 

chassis.waitUntilDone();
rightReset();

chassis.moveToPose(-70, chassis.getPose().y, 270, 900, {.horizontalDrift = 2, .lead = 0, .maxSpeed=100, .minSpeed=50, });
//chassis.moveToPoint(, 45, int timeout)
pros::delay(300);

        //* LONG GOAL //
//checkcolor = true;

chassis.moveToPoint(-25, chassis.getPose().y, 1000, {false, 90, 0}); //LOAD
loadd(false, 50);
chassis.waitUntilDone();
arm.set_value(false);
driveFortime(-85, 650, 270, 1.5);
//pros::delay(800);
armm(true, 150);
chassis.waitUntilDone();
rightReset();

chassis.moveToPoint(-40, chassis.getPose().y, 600, {true, 90, 0});

        //* CUM 3 BLOCKS //

chassis.moveToPose(-24, 21, 180, 1500, {true, 2, 0.1, 80, 20}, true);

loadd(true, 1200);

chassis.moveToPose(-12, 6.1, 315, 1300, {false, 2 ,0, 100, 0});
//goall(false, 1200);

//chassis.turnToHeading(310, 500);
//chassis.moveToPoint(-8, 14, 1000, {false, 90, 40});

chassis.waitUntilDone();
goal.set_value(false);
gproll(-127, -110);
pros::delay(600);
load.set_value(false);
chassis.setPose(-9, 9, chassis.getPose().theta);

       //* DESCORE //
chassis.moveToPose(-35, 40.3, 290, 1000, {.horizontalDrift = 2, .lead = 0.1, .maxSpeed = 70, .minSpeed = 0 });
gproll(0,0);
armm(false, 1200);
chassis.moveToPose(-13, 39.2, 270, 1800, {.forwards = false, .lead = 0, .maxSpeed = 70, .minSpeed = 0 });
//chassis.moveToPose(-12, 39, 300, 1800, {.forwards = true, .lead = 0, .maxSpeed = 70, .minSpeed = 0 }); 
chassis.turnToHeading(0, 500);
chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);
pros::delay(4300);
chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);



} */


void left_up(){

pre_auton_piston(true, true, true);

pros::Task color_checker(colorTask);
chassis.setPose(-46,15,0);
//odomReset();
gproll(-127,-127);

        //* LOAD // 

chassis.moveToPose(-48, 45.5, 270, 1000, {.horizontalDrift = 2, .lead = 0, .maxSpeed=127, .minSpeed=40, }, true);
loadd(true, 300); 

chassis.waitUntilDone();
rightReset();

chassis.moveToPose(-70, chassis.getPose().y, 270, 900, {.horizontalDrift = 2, .lead = 0, .maxSpeed=100, .minSpeed=50, });
//chassis.moveToPoint(, 45, int timeout)
pros::delay(300);

        //* LONG GOAL //
//checkcolor = true;

chassis.moveToPoint(-25, chassis.getPose().y, 1000, {false, 127, 30}); 
loadd(false, 50);
chassis.waitUntilDone();
arm.set_value(false);
driveFortime(-85, 650, 270, 1.5);
//pros::delay(800);
armm(true, 150);
chassis.setPose(-27, 48, chassis.getPose().theta);
chassis.waitUntilDone();
rightReset();

//chassis.moveToPoint(-40, chassis.getPose().y, 600, {true, 90, 0});

        //* CUM 3 BLOCKS //

chassis.moveToPose(-24, 21, 180, 1500, {true, 2, 0.1, 100, 20}, true);

loadd(true, 1200);

chassis.moveToPose(-9, 9, 315, 1300, {false, 2 ,0, 100, 0});
//goall(false, 1200);

/*chassis.turnToHeading(310, 500);
chassis.moveToPoint(-8, 14, 1000, {false, 90, 40});*/

chassis.waitUntilDone();
goal.set_value(false);
gproll(-127, -110);
pros::delay(600);
load.set_value(false);
chassis.setPose(-9, 9, chassis.getPose().theta);

       //* DESCORE //
chassis.moveToPose(-35, 40.3, 290, 1000, {.horizontalDrift = 2, .lead = 0.1, .maxSpeed = 110, .minSpeed = 0 });
gproll(0,0);
armm(false, 1200);
chassis.moveToPose(-13, 39.2, 270, 1800, {.forwards = false, .lead = 0, .maxSpeed = 127, .minSpeed = 0 });
//chassis.moveToPose(-12, 39, 300, 1800, {.forwards = true, .lead = 0, .maxSpeed = 70, .minSpeed = 0 }); 
chassis.turnToHeading(0, 500);
chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);
pros::delay(4300);
chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);



}



/*void right_down(){

pre_auton_piston(true, true, true);
//pros::Task color_checker(colorTask);
chassis.setPose(-46,-15,180);

gproll(-127,-127);

        //* LOAD // 
chassis.moveToPose(-48, -45, 270, 1200, {.horizontalDrift = 2, .lead = 0, .maxSpeed=95, .minSpeed=40, }, true);
loadd(true, 300); 

chassis.waitUntilDone();
leftReset();
chassis.moveToPose(-64, chassis.getPose().y, 270, 1200, {.horizontalDrift = 2, .lead = 0, .maxSpeed=65, .minSpeed=30, });
pros::delay(600);

        //* LONG GOAL //
//checkcolor = true;

chassis.moveToPoint(-20, chassis.getPose().y, 1000, {false, 90, 50}); 
loadd(false, 50);
chassis.waitUntilDone();
arm.set_value(false);  
//pros::delay(800);
driveFortime(-100, 700, 270, 1.5);
chassis.waitUntilDone();
leftReset();

        //* CUM 3 BLOCKS //

chassis.moveToPose(-24, -22, 30, 1500, {.horizontalDrift = 2, .lead = 0.1, .maxSpeed = 120, .minSpeed = 0 }, true);

pros::delay(500);

gproll(-127,0);
arm.set_value(true); 

chassis.moveToPoint(-12, -10, 900, {true, 50, 0});
pros::delay(300);
gproll(0, 0);
pros::delay(200);
chassis.waitUntilDone();
intake.set_value(false);
gproll(80,40);
pros::delay(1200);

//chassis.setPose(-7, -7, chassis.getPose().theta);


       //* DESCORE //


chassis.moveToPose(-37, -45, 48, 1800, {false, 2, 0.05, 90, 30});
gproll(0,0);
//chassis.moveToPose(-5, -40, 95, 1800, {.forwards = true, .lead = 0, .maxSpeed = 120, .minSpeed = 70 });
chassis.turnToHeading(93, 500);
arm.set_value(false);
chassis.moveToPoint(-19, -44, 1200, {true, 100, 50});
//driveFortime(80, 1000, 88, 1.5);
chassis.turnToHeading(45, 500);

pros::delay(5000);
chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);


} */



void right_down(){

pre_auton_piston(true, true, true);
//pros::Task color_checker(colorTask);
chassis.setPose(-46,-15,180);

gproll(-127,-127);

        //* LOAD // 
chassis.moveToPose(-48, -45, 270, 1200, {.horizontalDrift = 2, .lead = 0, .maxSpeed=127, .minSpeed=40, }, true);
loadd(true, 300); 

chassis.waitUntilDone();
leftReset();
chassis.moveToPose(-64, chassis.getPose().y, 270, 1200, {.horizontalDrift = 2, .lead = 0, .maxSpeed=65, .minSpeed=30, });
pros::delay(600);

        //* LONG GOAL //
//checkcolor = true;

chassis.moveToPoint(-25, chassis.getPose().y, 1000, {false, 127, 30}); 
loadd(false, 50);
chassis.waitUntilDone();
arm.set_value(false);  
//pros::delay(800);
driveFortime(-100, 700, 270, 1.5);
chassis.waitUntilDone();
chassis.setPose(-47, -48, chassis.getPose().y);
leftReset();

        //* CUM 3 BLOCKS //

chassis.moveToPose(-24, -22, 30, 1500, {.horizontalDrift = 2, .lead = 0.1, .maxSpeed = 120, .minSpeed = 0 }, true);

pros::delay(500);

gproll(-127,0);
arm.set_value(true); 

chassis.moveToPoint(-12, -10, 900, {true, 50, 0});
pros::delay(300);
gproll(0, 0);
pros::delay(200);
chassis.waitUntilDone();
intake.set_value(false);
gproll(80,40);
pros::delay(1200);

//chassis.setPose(-7, -7, chassis.getPose().theta);


       //* DESCORE //


chassis.moveToPose(-37, -45, 48, 1800, {false, 2, 0.05, 120, 30});
gproll(0,0);
//chassis.moveToPose(-5, -40, 95, 1800, {.forwards = true, .lead = 0, .maxSpeed = 120, .minSpeed = 70 });
chassis.turnToHeading(93, 500);
arm.set_value(false);
chassis.moveToPoint(-19, -44, 1200, {true, 100, 50});
//driveFortime(80, 1000, 88, 1.5);
chassis.turnToHeading(45, 500);

pros::delay(5000);
chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);


}




void right_7blocks(){

pre_auton_piston(true, true, true);

pros::Task color_checker(colorTask);
chassis.setPose(-50,-10,90);

    //* CUM 3 BLOCKS  //
gproll(-127,-127);


chassis.moveToPose(-21, -22, 100, 1200, {true, 2, 0.05 , 100, 20}, true);

loadd(true, 850);

    //*  LOAD  // 
chassis.moveToPose(-60, -44.5, 270, 2200, {.forwards =true, .lead = 0.2, .maxSpeed = 120, .minSpeed=40 }); 
chassis.waitUntilDone();
leftReset();

chassis.moveToPose(-66.8, chassis.getPose().y, 270, 1000, {.horizontalDrift = 2, .lead = 0, .maxSpeed=70, .minSpeed=40, });
pros::delay(500);

    //* LONG GOAL  //
//checkcolor = true;

chassis.moveToPoint(-20,-47.5, 1100, {false, 100}); 
pros::delay(200);
chassis.waitUntilDone();
arm.set_value(false);
load.set_value(false);
pros::delay(1600);
//chassis.setPose(-30, -45, chassis.getPose().theta);
chassis.waitUntilDone();
leftReset();

    //*  DESCORE  //
chassis.moveToPose(-49, -67, 265, 1500, {true, 2, 0.1, 120, 40});
gproll(0,0);
chassis.moveToPose(-10, -65, 270, 1500, {.forwards =false, .lead = 0, .maxSpeed = 100, .minSpeed=40});

chassis.turnToHeading(0, 500);
chassis.setBrakeMode(pros::E_MOTOR_BRAKE_HOLD);

pros::delay(4300);
chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);

}







void awp(){

pre_auton_piston(true, true, true);
//pros::Task color_checker(colorTask);
chassis.setPose(-46,-4,0);
    //* DAY BOT //
gproll(-127,-127);
chassis.moveToPoint(-46, 6, 800, {true, 100, 30});

    //*  LOAD 1 //
chassis.moveToPose(-46, -44, 0, 1300, {false, 2, 0, 100, 30});
loadd(true, 1100);
chassis.turnToHeading(270, 400);
chassis.waitUntilDone();
//leftReset();
chassis.moveToPoint(-62.9, -45, 1100, {true, 50, 0});

pros::delay(500);

    //* LONG GOAL //
chassis.moveToPoint(-15, -49, 1050, {false, 110, 80}); 
chassis.waitUntilDone();
load.set_value(false);
arm.set_value(false);  
//pros::delay(500);
driveFortime(-100, 700, 270, 1.5);
//leftReset();


    //* CUM 3_1  //
chassis.moveToPose(-24, -22, 5, 1300, {.horizontalDrift = 2, .lead = 0.1, .maxSpeed = 120, .minSpeed = 0 }, true);
pros::delay(300);
arm.set_value(true);
loadd(true, 800);
load.set_value(false);
chassis.turnToHeading(-3, 250);

    //* CUM 3_2  //
chassis.moveToPose(-24, 21, 355, 1300, {.horizontalDrift = 2, .lead = 0, .maxSpeed = 120, .minSpeed = 70 }, true);
loadd(true, 900);

    //* LONG GOAL 2 //
chassis.moveToPose(-45, 45.8, 270, 1500, {.horizontalDrift = 2, .lead = 0, .maxSpeed = 127, .minSpeed = 50 }, true);
chassis.waitUntilDone();
rightReset();
chassis.moveToPose(-20, 47.5, 270, 700, {false, 2, 0, 120, 110});
chassis.waitUntilDone();
arm.set_value(false);  
//pros::delay(700);
driveFortime(-100, 800, 270, 1.5);
armm(true, 400);
//chassis.setPose(-27, 46, chassis.getPose().theta);
chassis.waitUntilDone();
rightReset();

    //* LOAD 2 //
chassis.moveToPose(-64, chassis.getPose().y, 270, 1400, {true, 2, 0, 70, 0});
pros::delay(300);
chassis.moveToPoint(-45, chassis.getPose().y, 400, {false, 100, 0});

    //* MID GOAL //
chassis.moveToPose(-13, 5, 325, 1300, {.forwards = false,  .lead = 0, .maxSpeed = 120, .minSpeed = 70}, true);
chassis.waitUntilDone();
gproll(-127, -120);
goal.set_value(false);
pros::delay(5000);

}


/*
void odomtestt(){
    
chassis.setPose(-46,15,0);

//gproll(-127,-127);

        //* LOAD // 
chassis.moveToPoint(-48, 38, 700);
//reset_x(-1);

//loadd(true, 300); 
chassis.moveToPose(-64, 43, 270, 1200, {.horizontalDrift = 2, .lead = 0, .maxSpeed=70, .minSpeed=40, });
chassis.moveToPoint(-20,44, 1300, {false, 90, 0}); //LOAD


//reset_x(-1);
pros::delay(1000);
//reset_y(1); 

controller.print(1, 0, "X:%.1f Y:%.1f T:%.1f", chassis.getPose().x, chassis.getPose().y, chassis.getPose().theta);
//odomReset(-1, 1);
//controller.print(1, 0, "dis y:%.d", dis_y.get_distance());
} */
