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




extern void colorTask();
extern bool checkcolor;

extern void loadd(bool mode, int time);
extern void armm(bool mode, int time);
extern void goall(bool mode, int time);
extern void intakee(bool mode, int time);
extern void pre_auton_piston(bool iintake, bool aarm, bool ggoal);

extern void gproll(int down, int up);

extern void driveFortime(int speed, int ms, float heading, float kP);
extern int elapsed;
extern int dt;