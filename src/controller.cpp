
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




// Chọn auton bằng nút UP/DOWN/A trên controller
// Gọi hàm này trong disabled() hoặc competition_initialize()

// ==================== AUTON SELECTOR CONTROLLER ====================
    int autonSelection = 0;  // Auton đang được chọn (mặc định = 0)
    bool autonConfirmed = false;

void auton_selector_controller() {
    const char* shortNames[] = {
        "L9 Blocks",
        "L7 Blocks", 
        "Left Up   ",
        "R9 Blocks ",
        "R7 Blocks ",
        "Right Down",
        "PID Test  ",
        "OptiCheck ",
    };
    const int COUNT = 8;

    int lastDisplayedSelection = -1;  // Theo dõi thay đổi từ brain
    bool lastConfirmed = false;

    // Helper: vẽ lại controller
    auto redraw_controller = [&]() {
        controller.clear();
        pros::delay(65);
        if (autonConfirmed) {
            controller.print(0, 0, "DA CHON:");
            pros::delay(65);
            controller.print(1, 0, shortNames[autonSelection]);
            pros::delay(65);
            controller.print(2, 0, "A=doi lai");
        } else {
            controller.print(0, 0, "AUTON SELECT");
            pros::delay(65);
            controller.print(1, 0, "> %s", shortNames[autonSelection]);
            pros::delay(65);
            controller.print(2, 0, "UP/DN  A=chon");
        }
        lastDisplayedSelection = autonSelection;
        lastConfirmed = autonConfirmed;
    };

    redraw_controller();  // Vẽ lần đầu

    while (true) {

        // ── Đồng bộ nếu brain thay đổi ──
        if (autonSelection != lastDisplayedSelection || autonConfirmed != lastConfirmed) {
            redraw_controller();
        }

        // ── UP: scroll lên ──
        if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_UP)) {
            autonSelection = (autonSelection - 1 + COUNT) % COUNT;
            autonConfirmed = false;
            // Sync brain highlight
            lv_buttonmatrix_clear_button_ctrl(btnMatrix, (autonSelection + 1) % COUNT, LV_BUTTONMATRIX_CTRL_CHECKED);
            lv_buttonmatrix_set_button_ctrl(btnMatrix, autonSelection, LV_BUTTONMATRIX_CTRL_CHECKED);
            lv_label_set_text_fmt(selectedLabel, "Chon: %s", autonNames[autonSelection]);
            redraw_controller();
        }

        // ── DOWN: scroll xuống ──
        if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_DOWN)) {
            autonSelection = (autonSelection + 1) % COUNT;
            autonConfirmed = false;
            // Sync brain highlight
            lv_buttonmatrix_clear_button_ctrl(btnMatrix, (autonSelection - 1 + COUNT) % COUNT, LV_BUTTONMATRIX_CTRL_CHECKED);
            lv_buttonmatrix_set_button_ctrl(btnMatrix, autonSelection, LV_BUTTONMATRIX_CTRL_CHECKED);
            lv_label_set_text_fmt(selectedLabel, "Chon: %s", autonNames[autonSelection]);
            redraw_controller();
        }

        // ── A: confirm hoặc đổi lại ──
        if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_A)) {
            if (autonConfirmed) {
                // Bấm A lần 2 = cho chọn lại
                autonConfirmed = false;
            } else {
                autonConfirmed = true;
                controller.rumble(". .");
            }
            redraw_controller();
        }

        pros::delay(50);
    }
}