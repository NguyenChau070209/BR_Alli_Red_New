#include "lemlib/chassis/chassis.hpp"
#include "liblvgl/widgets/buttonmatrix/lv_buttonmatrix.h"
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
#include "lemlib/api.hpp"
#include "api.h"
#include "pros/optical.hpp"
#include "liblvgl/lvgl.h"
#include "func.hpp"


// ==================== AUTON SELECTOR ====================

// Danh sách auton
const char* autonNames[] = {
    "1. Left 9 Blocks",
    "2. Left 7 Blocks",
    "3. Left Up",
    "4. Right 9 Blocks",
    "5. Right 7 Blocks",
    "6. Right Down",
    "7. PID Test",
    "8. Opti Check"
};
const int AUTON_COUNT = 8;

    int autonSelection = 0;  // Auton đang được chọn (mặc định = 0)
    bool autonConfirmed = false;

// LVGL objects
lv_obj_t* btnMatrix = nullptr;
lv_obj_t* selectedLabel = nullptr;

// Callback brain — chỉ cần set biến, controller loop sẽ tự redraw
static void btnm_event_handler(lv_event_t* e) {
    lv_obj_t* obj = lv_event_get_target_obj(e);
    uint32_t id = lv_buttonmatrix_get_selected_button(obj);
    if (id < (uint32_t)AUTON_COUNT) {
        lv_buttonmatrix_clear_button_ctrl(obj, autonSelection, LV_BUTTONMATRIX_CTRL_CHECKED);
        autonSelection = (int)id;
        autonConfirmed = true;
        lv_buttonmatrix_set_button_ctrl(obj, autonSelection, LV_BUTTONMATRIX_CTRL_CHECKED);
        lv_label_set_text_fmt(selectedLabel, "Chon: %s", autonNames[autonSelection]);
        // Không cần đụng controller ở đây — loop trong auton_selector_controller() tự detect
    }
}

// Vẽ Brain Screen với LVGL
void draw_brain_screen() {
        lv_obj_clean(lv_screen_active());

    lv_obj_t* title = lv_label_create(lv_screen_active());
    lv_label_set_text(title, "=== EDS_BUNREAL ===");
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 5);

    static const char* btnm_map[] = {
        "Left_9", "Left_7", "Left_Up", "\n",
        "Right_9", "Right_7", "Right_down", "awp",
        "\n", "\n", ""
    };

    btnMatrix = lv_buttonmatrix_create(lv_screen_active());
    lv_buttonmatrix_set_map(btnMatrix, btnm_map);
    lv_obj_set_size(btnMatrix, 460, 160);
    lv_obj_align(btnMatrix, LV_ALIGN_TOP_MID, 0, 30);

    // Bật checkable cho TẤT CẢ các nút trước
    for (int i = 0; i < AUTON_COUNT; i++) {
        lv_buttonmatrix_set_button_ctrl(btnMatrix, i, LV_BUTTONMATRIX_CTRL_CHECKABLE);
    }

    lv_obj_add_event_cb(btnMatrix, btnm_event_handler, LV_EVENT_VALUE_CHANGED, NULL);

    // Highlight nút mặc định
    lv_buttonmatrix_set_button_ctrl(btnMatrix, autonSelection, LV_BUTTONMATRIX_CTRL_CHECKED);

    selectedLabel = lv_label_create(lv_screen_active());
    lv_label_set_text_fmt(selectedLabel, "Chon: %s", autonNames[autonSelection]);
    lv_obj_align(selectedLabel, LV_ALIGN_BOTTOM_MID, 0, -10);
}

// ==================== PROS CALLBACKS ====================

void on_center_button() {
    static bool pressed = false;
    pressed = !pressed;
    if (pressed) pros::lcd::set_text(2, "I was pressed!");
    else pros::lcd::clear_line(2);
}

pros::Task* odom_display_task = nullptr;

void initialize() {
    pros::lcd::initialize();
    chassis.calibrate();

    // Vẽ màn hình Brain
    draw_brain_screen();

    pros::delay(20);
    controller.rumble(".");

  /* odom_display_task = new pros::Task([]() {
        while (true) {
            lemlib::Pose pose = chassis.getPose();
            controller.print(1, 0, "X:%.1f Y:%.1f T:%.1f", pose.x, pose.y, pose.theta);
            pros::delay(50);
        } 
    }); */

}


void disabled() {
}



void competition_initialize() {
    int lastShown = -1;
    chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
    //! CONTROLLER CODE CHOOSING
        if (autonSelection != lastShown) {
        //controller.print(0, 0, autonNames[autonSelection]);
            lastShown = autonSelection;
        }
    chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);

}

// ==================== AUTONOMOUS ====================

void autonomous() {

        int lastShown = -1;
    //! CONTROLLER CODE CHOOSING
        if (autonSelection != lastShown) {
       // controller.print(0, 0, autonNames[autonSelection]);
            lastShown = autonSelection;
        }


    switch (autonSelection) {
        case 0: left_9blocks();  break;
        case 1: left_7blocks();  break;
        case 2: left_up();       break;
        case 3: right_9blocks(); break;
        case 4: right_7blocks(); break;
        case 5: right_down();    break;
        case 6: awp();      break;
        case 7: ;     break;
        default: break;
    }
    chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);


}

void opcontrol() {




    //! VARIABLE
    intake.set_value(true);
    chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);

	bool toggleDescoreMid = false;
    bool toggleIndexer = true;
    bool toggleLoad = false;
    bool toggleArm = true;
    bool toggleIntake = true;

    //lemlib::Pose pose = chassis.getPose();


    while (true) {



        chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
        // get joystick positions
        int leftY = controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
        int rightX = controller.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);
        // move the chassis with curvature drive
        chassis.arcade(leftY, rightX, true, 0.5);
        
        //controller.print(1, 0, "X:%.1f Y:%.1f T:%.1f", chassis.getPose().x, chassis.getPose().y, chassis.getPose().theta);
        //controller.print(0, 0, "dis: %d, c: %d", dis_x.get_distance(), dis_x.get_confidence());

        

 

		
    //! MOTOR GROUP //!
     /** 
        + R2 - vào blocks 
        + R1 - ra blocks
        + L1 - upper mid
        + B - lowwer mid */

    if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_R2)){
      gproll(-127,-127);
    } else if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_R1)) {
      gproll(127,127);
    } else if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_L1)){
      gproll(127,74);
    }// else  if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_B)) {
      //gproll(-53,-127);
      //toggleIntake =!toggleIntake;}
     else {
      gproll(0,0);
    }
    
        //INTAKE - B
        if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_B)) {
        toggleIntake =!toggleIntake;
        }

        //* ARM - L2
        if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_L2)) {
        toggleArm = !toggleArm;
        }
        
        //* INDEXER - DOWN
        if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_DOWN)) {
        toggleIndexer = !toggleIndexer;
        }
        
        //* LOAD - RIGHT
        if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_RIGHT)) {
        toggleLoad = !toggleLoad;
        }
        
        //* DESCORE MID - Y
        if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_Y)) {
        toggleDescoreMid = !toggleDescoreMid;
        }
        
        
        descore.set_value(toggleDescoreMid);
        load.set_value(toggleLoad);
        goal.set_value(toggleIndexer);
        arm.set_value(toggleArm);
        intake.set_value(toggleIntake);
        
    //! TEST CODE
	if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_UP)) {
      
		autonomous();
        pros::delay(5000);
		}
     

    if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_LEFT)) {
		
        //odomtestt();
        pros::delay(5000);
	}

    // delay to save resources
    pros::delay(10);
        

} }