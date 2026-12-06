#include "main.h"

/////
// For installation, upgrading, documentations, and tutorials, check out our website!
// https://ez-robotics.github.io/EZ-Template/
/////

// These are out of 127
const int DRIVE_SPEED = 110;
const int TURN_SPEED = 90;
const int SWING_SPEED = 110;

///
// Constants
///
void default_constants() {
  // P, I, D, and Start I
  chassis.pid_drive_constants_set(16.0, 0.0, 80.0);         // Fwd/rev constants, used for odom and non odom motions
  chassis.pid_heading_constants_set(11.0, 0.0, 20.0);        // Holds the robot straight while going forward without odom
  chassis.pid_turn_constants_set(4, 0.05, 30.0, 15.0);     // Turn in place constants
  chassis.pid_swing_constants_set(6.0, 0.0, 65.0);           // Swing constants
  chassis.pid_odom_angular_constants_set(6.5, 0.0, 52.5);    // Angular control for odom motions
  chassis.pid_odom_boomerang_constants_set(5.8, 0.0, 32.5);  // Angular control for boomerang motions

  // Exit conditions
  chassis.pid_turn_exit_condition_set(90_ms, 3_deg, 250_ms, 7_deg, 500_ms, 500_ms);
  chassis.pid_swing_exit_condition_set(90_ms, 3_deg, 250_ms, 7_deg, 500_ms, 500_ms);
  chassis.pid_drive_exit_condition_set(90_ms, 1_in, 250_ms, 3_in, 500_ms, 500_ms);
  chassis.pid_odom_turn_exit_condition_set(90_ms, 3_deg, 250_ms, 7_deg, 500_ms, 750_ms);
  chassis.pid_odom_drive_exit_condition_set(90_ms, 1_in, 250_ms, 3_in, 500_ms, 750_ms);
  chassis.pid_turn_chain_constant_set(3_deg);
  chassis.pid_swing_chain_constant_set(5_deg);
  chassis.pid_drive_chain_constant_set(3_in);

  // Slew constants
  chassis.slew_turn_constants_set(3_deg, 70);
  chassis.slew_drive_constants_set(3_in, 60);
  chassis.slew_swing_constants_set(3_in, 80);

  // The amount that turns are prioritized over driving in odom motions
  // - if you have tracking wheels, you can run this higher.  1.0 is the max
  chassis.odom_turn_bias_set(0.99); //was 0.9

  chassis.odom_look_ahead_set(10_in);           // This is how far ahead in the path the robot looks at
  chassis.odom_boomerang_distance_set(10_in);  // This sets the maximum distance away from target that the carrot point can be
  chassis.odom_boomerang_dlead_set(0.5);     // This handles how aggressive the end of boomerang motions are

  chassis.pid_angle_behavior_set(ez::shortest);  // Changes the default behavior for turning, this defaults it to the shortest path there
}

void skills_1_odom(){
  //Set starting angle + close claw
  chassis.drive_angle_set(180_deg);
  chassis.odom_xyt_set(72_in, 8_in, 180_deg);
  ClawContract(true);

  //Push into toggle twice
  chassis.pid_drive_set(-3_in, 127);
  chassis.pid_wait_quick_chain();
  chassis.pid_odom_set({{72_in, 5_in}, fwd, 127}, false);
  pros::delay(700);
  chassis.pid_odom_set({{72_in, 11_in}, rev, 127}, true);
  chassis.pid_wait_quick();
  chassis.pid_odom_set({{72_in, 4_in}, fwd, 127}, false);
  pros::delay(700);
  chassis.odom_xyt_set(72_in, 8.5_in, 180_deg);

  //Move away from toggle
  chassis.pid_odom_set({{72_in, 27_in}, rev, 127}, true);
  CascadeMoveRelative(-100,127);
  ClawArmMoveTo(CLAW_ARM_LOW);
  chassis.pid_wait();

  //Turn towards goal and score preload
  chassis.pid_odom_set({{89_in, 23.5_in, 90_deg}, fwd, 110}, true);
  chassis.pid_wait_quick();
  CascadeMoveRelative(90,127);
  chassis.pid_drive_set(-1_in, 100);
  // chassis.pid_wait();
  pros::delay(100);
  ClawContract(false);
  pros::delay(100);
  chassis.odom_xyt_set(90_in, 24_in, 90_deg);

  //Move away to second cup and clamp it
  chassis.pid_drive_set(-4_in, 127);
  chassis.pid_wait_quick_chain();
  chassis.pid_odom_set({{72.5_in, 23.5_in}, rev, 90}, true); //was 24.0 //was 23.75 //was 72
  chassis.pid_wait_quick_chain();
  chassis.pid_odom_set({{87.5_in, 39.25_in}, fwd, 70}, true); //was 39.75 //was 39.5 //was 87
  chassis.pid_wait_quick();
  chassis.pid_drive_set(6.5_in, 40);
  chassis.pid_wait();
  ClawContract(true);
  pros::delay(100);
  CascadeMoveRelative(-500, 127);
  clawArm.move_relative(-9, 50);

  //Score second cup
  chassis.pid_odom_set({{98.5_in, 29_in, 180_deg}, fwd, 110}, true);
  chassis.pid_wait_quick();
  CascadeMoveRelative(300, 127);
  pros::delay(350); 
  ClawContract(false);
  pros::delay(150); 
  chassis.odom_xyt_set(96_in, 30_in, 180_deg);

  //Back up and grab third cup
  chassis.pid_odom_set({{96_in, 48_in}, rev, 127}, true);
  chassis.pid_wait();
  CascadeMoveRelative(200, 127);
  chassis.pid_odom_set({{110.2_in, 28_in}, fwd, 110}, true);
  chassis.pid_wait();
  pros::delay(100);
  chassis.pid_drive_set(6.75_in, 30); //was 5.5
  chassis.pid_wait();
  ClawContract(true);
  pros::delay(100);

  //back up and score third cup
  chassis.pid_odom_set({{93_in, 48_in}, rev, 127}, true);
  CascadeMoveRelative(-1000, 127);
  clawArm.move_relative(-9, 50);
  chassis.pid_wait_quick();
  chassis.pid_odom_set({{94.5_in, 29.5_in, 180_deg}, fwd, 100}, true);
  chassis.pid_wait_quick();
  CascadeMoveRelative(300, 127);
  pros::delay(500); 
  ClawContract(false);
  pros::delay(250); 
  chassis.odom_xyt_set(96_in, 30_in, 180_deg);

  //Back up and align with wall
  chassis.pid_odom_set({{96_in, 34_in}, rev, 127}, true);
  chassis.pid_wait();
  CascadeMoveRelative(700, 127);
  chassis.pid_odom_set({{131_in, 24_in}, rev, 110}, true);
  chassis.pid_wait();
  chassis.pid_drive_set(-8_in, 80);
  pros::delay(1000); 
  chassis.pid_drive_set(-4_in, 40);
  pros::delay(500); 
  chassis.odom_xyt_set(138_in, 32_in, 270_deg);

  //Move to line up with match loader
  chassis.pid_swing_set(ez::RIGHT_SWING, 175_deg, 120, -20);
  chassis.pid_wait();

  //Drive into match loader and clamp cup
  chassis.pid_odom_set({{134.0_in, 11_in}, fwd, 110}, true);
  chassis.pid_wait();
  chassis.pid_odom_set({{134.5_in, 6.95_in}, fwd, 110}, true);
  chassis.pid_wait_quick();
  ClawContract(true);
  chassis.odom_y_set(8_in); 

  //Move and score 1st match load cup
  chassis.pid_odom_set({{133_in, 20_in}, rev, 110}, true);
  pros::delay(200); 
  CascadeMoveRelative(-1800, 127);
  chassis.pid_wait_quick();
  pros::delay(1500); 
  chassis.pid_odom_set({{108_in, 18_in}, fwd, 80}, true); //was 109
  chassis.pid_wait_quick();
  CascadeMoveRelative(-200, 127);
  pros::delay(1100); 
  CascadeMoveRelative(450, 127);
  pros::delay(900); 
  ClawContract(false);
  pros::delay(250); 
  chassis.odom_xyt_set(106_in, 24_in, 270_deg);

  //Back up and align with wall
  CascadeMoveRelative(800, 127);
  chassis.pid_odom_set({{131_in, 22_in}, rev, 110}, true);
  chassis.pid_wait();
  chassis.pid_drive_set(-8_in, 80);
  pros::delay(1000); 
  chassis.pid_drive_set(-4_in, 40);
  pros::delay(500); 
  chassis.odom_xyt_set(138_in, 24_in, 270_deg);

  //Move to line up with match loader
  chassis.pid_swing_set(ez::RIGHT_SWING, 175_deg, 120, -20);
  chassis.pid_wait();

  //Drive into match loader and clamp 2nd cup
  chassis.pid_odom_set({{132.35_in, 11_in}, fwd, 110}, true);
  chassis.pid_wait();
  chassis.pid_odom_set({{132.35_in, 6.25_in}, fwd, 110}, true);
  chassis.pid_wait_quick();
  pros::delay(200); 
  ClawContract(true);
  chassis.odom_y_set(8_in); 

  //Move and score 2nd match load cup
  chassis.pid_odom_set({{133_in, 20_in}, rev, 110}, true);
  pros::delay(200); 
  CascadeMoveRelative(-1450, 127);
  ClawArmMoveTo(CLAW_ARM_HIGH);
  pros::delay(400); 
  ClawTilt(true);
  chassis.pid_wait_quick();
  pros::delay(1000); 
  chassis.pid_odom_set({{109_in, 19.5_in}, fwd, 80}, true);
  chassis.pid_wait_quick();
  pros::delay(700); 
  CascadeMoveRelative(550, 127);
  pros::delay(700); 
  ClawContract(false);
  pros::delay(250); 
  chassis.odom_xyt_set(106_in, 24_in, 270_deg);

  //Back up and align with wall
  CascadeMoveRelative(750, 127);
  chassis.pid_odom_set({{131_in, 23.5_in}, rev, 110}, true);
  chassis.pid_wait();
  ClawArmMoveTo(CLAW_ARM_LOW);
  ClawTilt(false);
  chassis.pid_drive_set(-8_in, 80);
  pros::delay(1000); 
  chassis.pid_drive_set(-4_in, 40);
  pros::delay(500); 
  chassis.odom_xyt_set(138_in, 24_in, 270_deg);

  //Move to line up with match loader
  chassis.pid_swing_set(ez::RIGHT_SWING, 175_deg, 120, -20);
  chassis.pid_wait();

  //Drive into match loader and clamp 3rd cup
  chassis.pid_odom_set({{132.5_in, 9_in}, fwd, 110}, true);
  chassis.pid_wait();
  chassis.pid_odom_set({{132.5_in, 4.25_in}, fwd, 110}, true);
  chassis.pid_wait_quick();
  pros::delay(200); 
  ClawContract(true);
  chassis.odom_y_set(8_in); 

  //Move and score 3rd match load cup
  chassis.pid_odom_set({{133_in, 19.5_in}, rev, 110}, true);
  pros::delay(200); 
  CascadeMoveRelative(-1650, 127);
  ClawArmMoveTo(CLAW_ARM_HIGH);
  pros::delay(700); 
  ClawTilt(true);
  chassis.pid_wait_quick();
  pros::delay(1000); 
  chassis.pid_odom_set({{109_in, 19.0_in}, fwd, 80}, true);
  chassis.pid_wait_quick();
  pros::delay(900); 
  CascadeMoveRelative(500, 90);
  pros::delay(800); 
  ClawContract(false);
  pros::delay(250); 
  // chassis.odom_xyt_set(106_in, 24_in, 270_deg);

  //Back up and move to center
  chassis.pid_odom_set({{120_in, 20_in}, rev, 127}, true);
  pros::delay(200); 
  CascadeMoveRelative(1000, 127);
  chassis.pid_wait_quick();
  ClawTilt(false);
  chassis.pid_odom_set({{82_in, 50_in}, fwd, 127}, true);
  chassis.pid_wait_quick();

}

void loader_1_odom(){
  // ----- New Code -----
  //Set starting angle + close claw
  chassis.drive_angle_set(180_deg);
  chassis.odom_xyt_set(72_in, 8_in, 180_deg);
  ClawContract(true);

  //Push into toggle twice
  chassis.pid_drive_set(-3_in, 127);
  chassis.pid_wait_quick_chain();
  chassis.pid_odom_set({{72_in, 5_in}, fwd, 127}, false);
  pros::delay(700);
  chassis.pid_odom_set({{72_in, 11_in}, rev, 127}, true);
  chassis.pid_wait_quick();
  chassis.pid_odom_set({{72_in, 4_in}, fwd, 127}, false);
  pros::delay(700);
  chassis.odom_xyt_set(72_in, 8.5_in, 180_deg);

  //Move away from toggle
  chassis.pid_odom_set({{72_in, 27_in}, rev, 127}, true);
  CascadeMoveRelative(-100,127);
  ClawArmMoveTo(CLAW_ARM_LOW);
  chassis.pid_wait();

  //Turn towards goal and score preload
  chassis.pid_odom_set({{89_in, 23.5_in, 90_deg}, fwd, 110}, true);
  chassis.pid_wait_quick();
  CascadeMoveRelative(90,127);
  chassis.pid_drive_set(-1_in, 100);
  // chassis.pid_wait();
  pros::delay(100);
  ClawContract(false);
  pros::delay(100);
  chassis.odom_xyt_set(90_in, 24_in, 90_deg);

  // //Move away to second cup and clamp it
  // chassis.pid_drive_set(-4_in, 127);
  // chassis.pid_wait_quick_chain();
  // chassis.pid_odom_set({{72.5_in, 23.5_in}, rev, 90}, true); //was 24.0 //was 23.75 //was 72
  // chassis.pid_wait_quick_chain();
  // chassis.pid_odom_set({{87.5_in, 39.25_in}, fwd, 70}, true); //was 39.75 //was 39.5 //was 87
  // chassis.pid_wait_quick();
  // chassis.pid_drive_set(6.5_in, 40);
  // chassis.pid_wait();
  // ClawContract(true);
  // pros::delay(100);
  // CascadeMoveRelative(-500, 127);
  // clawArm.move_relative(-9, 50);

  // //Score second cup
  // chassis.pid_odom_set({{98.5_in, 29_in, 180_deg}, fwd, 110}, true);
  // chassis.pid_wait_quick();
  // CascadeMoveRelative(300, 127);
  // pros::delay(350); 
  // ClawContract(false);
  // pros::delay(150); 
  // chassis.odom_xyt_set(96_in, 30_in, 180_deg);

  // //Back up and grab third cup
  // chassis.pid_odom_set({{96_in, 48_in}, rev, 127}, true);
  // chassis.pid_wait();
  // CascadeMoveRelative(200, 127);
  // chassis.pid_odom_set({{110.2_in, 28_in}, fwd, 110}, true);
  // chassis.pid_wait();
  // pros::delay(100);
  // chassis.pid_drive_set(6.75_in, 30); //was 5.5
  // chassis.pid_wait();
  // ClawContract(true);
  // pros::delay(100);

  // //back up and score third cup
  // chassis.pid_odom_set({{93_in, 48_in}, rev, 127}, true);
  // CascadeMoveRelative(-1000, 127);
  // clawArm.move_relative(-9, 50);
  // chassis.pid_wait_quick();
  // chassis.pid_odom_set({{94.5_in, 29.5_in, 180_deg}, fwd, 100}, true);
  // chassis.pid_wait_quick();
  // CascadeMoveRelative(300, 127);

  // ----- Old Code -----

  // //Set starting angle + close claw
  // chassis.drive_angle_set(180_deg);
  // chassis.odom_xyt_set(72_in, 8_in, 180_deg);
  // ClawContract(true);

  // //Push into toggle twice
  // // chassis.pid_odom_set({{72_in, 14_in}, rev, 127}, true);
  // // chassis.pid_wait_quick();
  // chassis.pid_odom_set({{72_in, 5_in}, fwd, 127}, false);
  // pros::delay(600);
  // chassis.pid_odom_set({{72_in, 12_in}, rev, 127}, true);
  // chassis.pid_wait_quick();
  // chassis.pid_odom_set({{72_in, 6_in}, fwd, 127}, false);
  // pros::delay(600);
  // chassis.odom_xyt_set(72_in, 8_in, 180_deg);

  // //Move away from toggle
  // chassis.pid_odom_set({{72_in, 28_in}, rev, 127}, true);
  // CascadeMoveRelative(-100,127);
  // ClawArmMoveTo(CLAW_ARM_LOW);
  // chassis.pid_wait();

  // //Turn towards goal and score preload
  // chassis.pid_odom_set({{90_in, 24_in, 90_deg}, fwd, 110}, true);
  // chassis.pid_wait_quick();
  // CascadeMoveRelative(90,127);
  // chassis.pid_drive_set(-1_in, 100);
  // chassis.pid_wait();
  // pros::delay(100);
  // ClawContract(false);
  // pros::delay(100);
  // chassis.odom_xyt_set(90_in, 24_in, 90_deg);

  //Move away to second cup and clamp it
  chassis.pid_drive_set(-4_in, 127);
  chassis.pid_wait_quick_chain();
  chassis.pid_odom_set({{72_in, 24_in}, rev, 127}, true);
  chassis.pid_wait_quick_chain();
  chassis.pid_odom_set({{87_in, 39.75_in}, fwd, 110}, true);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(5.5_in, 40);
  chassis.pid_wait();
  ClawContract(true);
  pros::delay(100);
  CascadeMoveRelative(-500, 127);
  clawArm.move_relative(-9, 50);

  //Score second cup
  chassis.pid_odom_set({{98.5_in, 29_in, 180_deg}, fwd, 110}, true);
  chassis.pid_wait_quick();
  CascadeMoveRelative(300, 127);
  pros::delay(350); 
  ClawContract(false);
  pros::delay(150); 
  chassis.odom_xyt_set(96_in, 30_in, 180_deg);

  //Back up and grab third cup
  chassis.pid_odom_set({{96_in, 48_in}, rev, 127}, true);
  chassis.pid_wait();
  CascadeMoveRelative(200, 127);
  chassis.pid_odom_set({{109.8_in, 28_in}, fwd, 110}, true);
  chassis.pid_wait();
  pros::delay(100);
  chassis.pid_drive_set(6.0_in, 30);
  chassis.pid_wait();
  ClawContract(true);
  pros::delay(100);

  //back up and score third cup
  chassis.pid_odom_set({{93_in, 48_in}, rev, 127}, true);
  CascadeMoveRelative(-1000, 127);
  clawArm.move_relative(-9, 50);
  chassis.pid_wait_quick();
  chassis.pid_odom_set({{94.5_in, 29.5_in, 180_deg}, fwd, 100}, true);
  chassis.pid_wait_quick();
  CascadeMoveRelative(300, 127);
}

void loader_2_odom(){
  //Set starting angle + close claw
  chassis.drive_angle_set(180_deg);
  chassis.odom_xyt_set(72_in, 8_in, 180_deg);
  ClawContract(true);

  //Push into toggle twice
  chassis.pid_drive_set(-3_in, 127);
  chassis.pid_wait_quick_chain();
  chassis.pid_odom_set({{72_in, 5_in}, fwd, 127}, false);
  pros::delay(700);
  chassis.pid_odom_set({{72_in, 11_in}, rev, 127}, true);
  chassis.pid_wait_quick();
  chassis.pid_odom_set({{72_in, 4_in}, fwd, 127}, false);
  pros::delay(700);
  chassis.odom_xyt_set(72_in, 8.5_in, 180_deg);

  //Move away from toggle
  chassis.pid_odom_set({{72_in, 28_in}, rev, 127}, true);
  CascadeMoveRelative(-100,127);
  ClawArmMoveTo(CLAW_ARM_LOW);
  chassis.pid_wait();

  //Turn towards goal and score preload
  chassis.pid_odom_set({{90_in, 24_in, 90_deg}, fwd, 110}, true);
  chassis.pid_wait_quick();
  CascadeMoveRelative(90,127);
  chassis.pid_drive_set(-1_in, 100);
  // chassis.pid_wait();
  pros::delay(100);
  ClawContract(false);
  pros::delay(100);
  chassis.odom_xyt_set(90_in, 24_in, 90_deg);

  //Move away to 1st wall cup and clamp it
  chassis.pid_odom_set({{72_in, 20_in}, rev, 110}, true);
  chassis.pid_wait_quick_chain();
  chassis.pid_odom_set({{82.75_in, 18_in}, fwd, 110}, true);
  chassis.pid_wait_quick_chain();
  chassis.pid_swing_set(ez::LEFT_SWING, 168_deg, 105, 8);
  pros::delay(525);
  ClawContract(true);
  pros::delay(100);
  CascadeMoveRelative(-500, 127);
  clawArm.move_relative(-9, 50);

  //Pull back and score on alliance goal
  chassis.pid_odom_set({{72_in, 17.5_in}, rev, 110}, true);
  chassis.pid_wait_quick_chain();
  chassis.pid_odom_set({{89_in, 22.5_in, 86_deg}, fwd, 110}, true);
  pros::delay(1100);
  CascadeMoveRelative(300, 127);
  pros::delay(350); 
  ClawContract(false);
  pros::delay(150); 
  // chassis.pid_wait_quick();
  chassis.odom_xyt_set(90_in, 24_in, 90_deg);

  //Move away from alliance goal and line up for 2nd wall cup
  chassis.pid_odom_set({{75_in, 20.25_in}, rev, 110}, true);
  chassis.pid_wait_quick_chain();
  CascadeMoveRelative(200, 127);
  chassis.pid_turn_set(-110_deg, 110);
  chassis.pid_wait();
  chassis.pid_odom_set({{63.5_in, 15.75_in}, fwd, 110}, true);
  chassis.pid_wait();

  //Swing into 2nd wall cup and clamp it
  chassis.pid_swing_set(ez::RIGHT_SWING, 168_deg, 105, 8);
  pros::delay(550);
  ClawContract(true);
  pros::delay(100);
  CascadeMoveRelative(-700, 127);

  //Pull back and score on neutral goal
  chassis.pid_odom_set({{75_in, 22_in}, rev, 127}, true);
  chassis.pid_wait_quick_chain();
  chassis.pid_odom_set({{47_in, 23.0_in, -86_deg}, fwd, 80}, true);
  pros::delay(1200);
  CascadeMoveRelative(250, 127); 
  chassis.pid_wait_quick_chain();

}

void nonloader_1_odom(){
  //Set starting angle + close claw
  chassis.drive_angle_set(180_deg);
  chassis.odom_xyt_set(72_in, 8_in, 180_deg);
  ClawContract(true);

  //Push into toggle twice
  chassis.pid_drive_set(-3_in, 127);
  chassis.pid_wait_quick_chain();
  chassis.pid_odom_set({{72_in, 5_in}, fwd, 127}, false);
  pros::delay(700);
  chassis.pid_odom_set({{72_in, 11_in}, rev, 127}, true);
  chassis.pid_wait_quick();
  chassis.pid_odom_set({{72_in, 4_in}, fwd, 127}, false);
  pros::delay(700);
  chassis.odom_xyt_set(72_in, 8.5_in, 180_deg);

  //Move away from toggle
  chassis.pid_odom_set({{72_in, 27_in}, rev, 127}, true);
  CascadeMoveRelative(-100,127);
  ClawArmMoveTo(CLAW_ARM_LOW);
  chassis.pid_wait();

  //Turn towards goal and score preload
  chassis.pid_odom_set({{54_in, 23.5_in, 270_deg}, fwd, 110}, true);
  chassis.pid_wait_quick();
  CascadeMoveRelative(90,127);
  chassis.pid_drive_set(-1_in, 100);
  chassis.pid_wait();
  pros::delay(100);
  ClawContract(false);
  pros::delay(150);
  chassis.odom_xyt_set(54_in, 24_in, 270_deg);

  //Move away to second cup and clamp it
  chassis.pid_drive_set(-4_in, 127);
  chassis.pid_wait_quick_chain();
  chassis.pid_odom_set({{72_in, 30_in}, rev, 127}, true);
  chassis.pid_wait_quick_chain();
  chassis.pid_odom_set({{55.2_in, 41_in}, fwd, 110}, true);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(5.25_in, 40);
  chassis.pid_wait();
  ClawContract(true);
  pros::delay(100);
  CascadeMoveRelative(-500, 127);
  clawArm.move_relative(-9, 50);

  //Score second cup
  chassis.pid_odom_set({{45.25_in, 30_in, 180_deg}, fwd, 110}, true);
  chassis.pid_wait_quick();
  CascadeMoveRelative(300, 127);
  pros::delay(350); 
  ClawContract(false);
  pros::delay(150); 
  chassis.odom_xyt_set(48_in, 30_in, 180_deg);

  //Back up and grab third cup
  chassis.pid_odom_set({{48_in, 48_in}, rev, 127}, true);
  chassis.pid_wait();
  CascadeMoveRelative(200, 127);
  chassis.pid_odom_set({{32.5_in, 28_in}, fwd, 127}, true);
  chassis.pid_wait();
  chassis.pid_drive_set(5.0_in, 30);
  chassis.pid_wait();
  ClawContract(true);
  pros::delay(100);
  CascadeMoveRelative(-1000, 127);
  clawArm.move_relative(-9, 50);

  //back up and score third cup
  chassis.pid_odom_set({{50_in, 48_in}, rev, 100}, true);
  chassis.pid_wait_quick();
  chassis.pid_odom_set({{48.5_in, 29.5_in, 180_deg}, fwd, 100}, true);
  chassis.pid_wait_quick();
  CascadeMoveRelative(300, 127);
}

void nonloader_2_odom(){
  //Set starting angle + close claw
  chassis.drive_angle_set(180_deg);
  chassis.odom_xyt_set(72_in, 8_in, 180_deg);
  ClawContract(true);

  //Push into toggle twice
  chassis.pid_drive_set(-3_in, 127);
  chassis.pid_wait_quick_chain();
  chassis.pid_odom_set({{72_in, 5_in}, fwd, 127}, false);
  pros::delay(700);
  chassis.pid_odom_set({{72_in, 11_in}, rev, 127}, true);
  chassis.pid_wait_quick();
  chassis.pid_odom_set({{72_in, 4_in}, fwd, 127}, false);
  pros::delay(700);
  chassis.odom_xyt_set(72_in, 8.5_in, 180_deg);

  //Move away from toggle
  chassis.pid_odom_set({{72_in, 27_in}, rev, 127}, true);
  CascadeMoveRelative(-100,127);
  ClawArmMoveTo(CLAW_ARM_LOW);
  chassis.pid_wait();

  //Turn towards goal and score preload
  chassis.pid_odom_set({{54_in, 23.5_in, 270_deg}, fwd, 110}, true);
  chassis.pid_wait_quick();
  CascadeMoveRelative(90,127);
  chassis.pid_drive_set(-1_in, 100);
  chassis.pid_wait();
  pros::delay(100);
  ClawContract(false);
  pros::delay(150);
  chassis.odom_xyt_set(54_in, 24_in, 270_deg);

  //Move away to 1st wall cup and clamp it
  chassis.pid_odom_set({{73_in, 18.0_in}, rev, 110}, true);
  chassis.pid_wait_quick_chain();
  chassis.pid_odom_set({{64_in, 16.0_in}, fwd, 110}, true);
  chassis.pid_wait_quick_chain();
  chassis.pid_swing_set(ez::RIGHT_SWING, 192_deg, 105, 8);
  pros::delay(600);
  ClawContract(true);
  pros::delay(150);
  CascadeMoveRelative(-500, 127);
  clawArm.move_relative(-9, 50);

  //Pull back and score 1st cup on alliance goal
  chassis.pid_odom_set({{72_in, 16_in}, rev, 110}, true);
  chassis.pid_wait_quick_chain();
  chassis.pid_odom_set({{56.5_in, 19.0_in, -86_deg}, fwd, 110}, true);
  pros::delay(1100);
  CascadeMoveRelative(300, 127);
  pros::delay(350); 
  ClawContract(false);
  pros::delay(150); 
  // chassis.pid_wait_quick();
  chassis.odom_xyt_set(54_in, 24_in, -90_deg);

  //Move away from alliance goal and line up for 2nd wall cup
  chassis.pid_odom_set({{71_in, 20.5_in}, rev, 110}, true);
  chassis.pid_wait_quick_chain();
  CascadeMoveRelative(200, 127);
  chassis.pid_turn_set(110_deg, 110);
  chassis.pid_wait();
  chassis.pid_odom_set({{83_in, 17.5_in}, fwd, 110}, true);
  chassis.pid_wait();

  //Swing into 2nd wall cup and clamp it
  chassis.pid_swing_set(ez::LEFT_SWING, 168_deg, 105, 8);
  pros::delay(550);
  ClawContract(true);
  pros::delay(100);
  CascadeMoveRelative(-700, 127);

  //Pull back and score on neutral goal
  chassis.pid_odom_set({{69_in, 25_in}, rev, 127}, true);
  chassis.pid_wait_quick_chain();
  chassis.pid_odom_set({{93_in, 26.0_in, -86_deg}, fwd, 80}, true);
  pros::delay(1200);
  CascadeMoveRelative(250, 127); 
  chassis.pid_wait_quick_chain();

}


void loader_1(){
  // Center of field is 0, 0. 0 degrees faces other side of field.
  // ═════ Calibration ══════════════════════════════════════════
  chassis.pid_odom_behavior_set(ez::shortest);
  chassis.odom_xyt_set(-66_in, 0_in, -180_deg);
  ClawContract(true);

  // Flip toggle to red
  chassis.pid_drive_set(-6_in, 127);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(9_in, 127);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(-6_in, 127);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(10_in, 127);
  pros::delay(400);
  chassis.pid_drive_set(-15.3_in, 50);
  CascadeMoveRelative(-100,127);
  ClawArmMoveTo(CLAW_ARM_LOW);
  pros::delay(2000);
  //pros::delay(200);

  // Score preload
  chassis.pid_turn_set(90_deg, TURN_SPEED);
  chassis.pid_wait_quick();
  clawArm.move_relative(-28, 50);
  chassis.pid_drive_set(11_in, DRIVE_SPEED-50);
  CascadeMoveRelative(80,127);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(2.9_in, DRIVE_SPEED-80);
  chassis.pid_wait();
  ClawContract(false);
  pros::delay(500);

  // Move to second stack
  chassis.pid_drive_set(-13_in, DRIVE_SPEED);
  chassis.pid_wait_quick();
  chassis.pid_turn_set(46_deg, TURN_SPEED);
  chassis.pid_wait_quick();

  // Grab second stack
  chassis.pid_drive_set(20_in, DRIVE_SPEED-50);
  chassis.pid_wait_quick();
  clawArm.move_relative(-2, 50);
  chassis.pid_drive_set(4_in, DRIVE_SPEED-90);
  chassis.pid_wait_quick();
  ClawContract(true);
  CascadeMoveRelative(-500, 127);
  clawArm.move_relative(-9, 50);
  chassis.pid_drive_set(6.5_in, DRIVE_SPEED-50);
  chassis.pid_wait_quick();

  // Turn and score second stack
  chassis.pid_turn_set(-180_deg, TURN_SPEED);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(10_in, DRIVE_SPEED-20);
  chassis.pid_wait_quick();
  CascadeMoveRelative(300,127);
  // pros::delay(700);
  // ClawContract(false);
  // pros::delay(400);
  // chassis.pid_drive_set(-4_in, DRIVE_SPEED);
  // chassis.pid_wait();
}


void loader_2() {
  // Center of field is 0, 0. 0 degrees faces other side of field.
  // ═════ Calibration ══════════════════════════════════════════
  chassis.pid_odom_behavior_set(ez::shortest);
  chassis.odom_xyt_set(-66_in, 0_in, -180_deg);
  ClawContract(true);

  // Flip toggle to red
  chassis.pid_drive_set(-6_in, 127);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(9_in, 127);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(-6_in, 127);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(10_in, 127);
  pros::delay(400);
  chassis.pid_drive_set(-15.7_in, 50);
  CascadeMoveRelative(-100,127);
  ClawArmMoveTo(CLAW_ARM_LOW);
  pros::delay(2000);
  //pros::delay(200);

  // Score preload
  chassis.pid_turn_set(90_deg, TURN_SPEED);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(11_in, DRIVE_SPEED-50);
  clawArm.move_relative(-3, 40);
  CascadeMoveRelative(100,127);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(2.9_in, DRIVE_SPEED-80);
  chassis.pid_wait();
  ClawContract(false);
  pros::delay(500);

  // Move to second stack
  chassis.pid_turn_set(80_deg, TURN_SPEED);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(-13_in, DRIVE_SPEED);
  chassis.pid_wait_quick();
  chassis.pid_turn_set(114_deg, TURN_SPEED); // was 115
  chassis.pid_wait_quick();
  chassis.pid_drive_set(15.5_in, DRIVE_SPEED-50); //was 19
  chassis.pid_wait_quick();
  CascadeMoveRelative(0,127);

  chassis.pid_swing_set(ez::LEFT_SWING, 168_deg, 105, 8);
  chassis.pid_wait_quick();

  //   // Sweep + grab second stack
  //   chassis.pid_turn_set(170_deg, TURN_SPEED);
  //   pros::delay(300);
  // chassis.pid_drive_set(-3_in, DRIVE_SPEED);
  // pros::delay(300);
  //   chassis.pid_turn_set(150_deg, TURN_SPEED);
  //  pros::delay(300);
  chassis.pid_drive_set(4.4_in, 100);
  pros::delay(100);
  ClawContract(true);

  // Score second stack
  CascadeMoveRelative(-600, 127);
  chassis.pid_turn_set(120_deg, TURN_SPEED);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(-10_in, DRIVE_SPEED);
  chassis.pid_wait_quick();
  chassis.pid_turn_set(62_deg, TURN_SPEED); 
  chassis.pid_wait_quick();
  chassis.pid_drive_set(5.7_in, DRIVE_SPEED-20);
  chassis.pid_wait_quick();
  CascadeMoveRelative(300,127);
  pros::delay(300);
  ClawContract(false);
  
}

void nonloader_1() {
  // Center of field is 0, 0. 0 degrees faces other side of field.
  // ═════ Calibration ══════════════════════════════════════════
  chassis.pid_odom_behavior_set(ez::shortest);
  chassis.odom_xyt_set(0_in, -66_in, -90_deg);
  ClawContract(true);

  // Flip toggle to red
  chassis.pid_drive_set(-6_in, 110);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(10_in, 127);
  pros::delay(400);
  chassis.pid_drive_set(-6_in, 110);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(10_in, 127);
  pros::delay(400);
  chassis.pid_drive_set(-14.9_in, 50);
  CascadeMoveRelative(-100,127);
  ClawArmMoveTo(CLAW_ARM_LOW);
  pros::delay(1500);

  // Score preload
  chassis.pid_turn_set(0_deg, 100);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(11_in, 110-50);
  CascadeMoveRelative(100,127);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(2.25_in, 110-80);
  chassis.pid_wait();
  // ClawTilt(true);
  pros::delay(200);
  ClawContract(false);
  pros::delay(300);

  // Move to second stack
  chassis.pid_drive_set(-11.35_in, DRIVE_SPEED);
  chassis.pid_wait_quick();
  chassis.pid_turn_set(46_deg, TURN_SPEED);
  chassis.pid_wait_quick();
  // ClawTilt(false);

  // Grab second stack
  chassis.pid_drive_set(20_in, DRIVE_SPEED-50);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(4_in, DRIVE_SPEED-90);
  chassis.pid_wait_quick();
  ClawContract(true);
  CascadeMoveRelative(-500, 127);
  chassis.pid_drive_set(6.5_in, DRIVE_SPEED-50);
  chassis.pid_wait_quick();

  // Turn and score second stack
  chassis.pid_turn_set(-90_deg, TURN_SPEED);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(10_in, DRIVE_SPEED-20);
  chassis.pid_wait_quick();
  CascadeMoveRelative(200,127);
  // pros::delay(700);
  // ClawContract(false);
  // pros::delay(400);
  // chassis.pid_drive_set(-4_in, DRIVE_SPEED);
  // chassis.pid_wait();

}

void nonloader_2() {
  // Center of field is 0, 0. 0 degrees faces other side of field.
  // ═════ Calibration ══════════════════════════════════════════
  chassis.pid_odom_behavior_set(ez::shortest);
  chassis.odom_xyt_set(0_in, -66_in, -90_deg);
  ClawContract(true);

  // Flip toggle to red
  chassis.pid_drive_set(-6_in, 110);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(10_in, 127);
  pros::delay(400);
  chassis.pid_drive_set(-6_in, 110);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(10_in, 127);
  pros::delay(400);
  chassis.pid_drive_set(-16_in, 50);
  CascadeMoveRelative(-100,127);
  ClawArmMoveTo(CLAW_ARM_LOW);
  pros::delay(1000);

  // Score preload
  chassis.pid_turn_set(0_deg, 100);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(11_in, 110-50);
  CascadeMoveRelative(100,127);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(3.5_in, 80);
  chassis.pid_wait_quick();
  // ClawTilt(true);
  ClawContract(false);
  pros::delay(300);

  // Move to second stack
  chassis.pid_drive_set(-12.75_in, DRIVE_SPEED);
  chassis.pid_wait_quick();
  chassis.pid_turn_set(46_deg, TURN_SPEED);
  chassis.pid_wait_quick();
  // ClawTilt(false);

  // Grab second stack
  chassis.pid_drive_set(20_in, DRIVE_SPEED-50);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(4.5_in, DRIVE_SPEED-90);
  chassis.pid_wait_quick();
  ClawContract(true);
  pros::delay(50);
  CascadeMoveRelative(-600, 127);
  chassis.pid_drive_set(7.5_in, DRIVE_SPEED-50);
  chassis.pid_wait_quick();

  // Turn and score second stack
  chassis.pid_turn_set(-90_deg, TURN_SPEED-30);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(12.75_in, DRIVE_SPEED-20);
  chassis.pid_wait_quick();
  CascadeMoveRelative(300,127);
  pros::delay(500);
  ClawContract(false);
  pros::delay(300);
  chassis.pid_drive_set(-20_in, DRIVE_SPEED);
  chassis.pid_wait_quick();
  CascadeMoveRelative(300,127);


  // Grab third stack
  chassis.pid_turn_set(-54_deg, TURN_SPEED);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(25.0_in, DRIVE_SPEED-30);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(5_in, DRIVE_SPEED-90);
  chassis.pid_wait_quick();
  ClawContract(true);
  pros::delay(200);
  CascadeMoveRelative(-1000, 127);
  chassis.pid_drive_set(4_in, DRIVE_SPEED);
  chassis.pid_wait_quick_chain();
  chassis.pid_turn_set(180_deg, TURN_SPEED);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(15_in, DRIVE_SPEED-80);
  chassis.pid_wait_quick();
  CascadeMoveRelative(300, 127);

}

void skills_auto_V1(){
  // Center of field is 0, 0. 0 degrees faces other side of field.
  // ═════ Calibration ══════════════════════════════════════════
  chassis.pid_odom_behavior_set(ez::shortest);
  chassis.odom_xyt_set(-66_in, 0_in, -180_deg);
  ClawContract(true);

  // Flip toggle to red
  chassis.pid_drive_set(-6_in, 127);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(9_in, 127);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(-6_in, 127);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(10_in, 127);
  pros::delay(400);
  chassis.pid_drive_set(-15.3_in, 50);
  CascadeMoveRelative(-100,127);
  ClawArmMoveTo(CLAW_ARM_LOW);
  pros::delay(2000);
  //pros::delay(200);

  // Score preload
  chassis.pid_turn_set(90_deg, TURN_SPEED);
  chassis.pid_wait_quick();
  clawArm.move_relative(-24, 50);
  chassis.pid_drive_set(11.2_in, DRIVE_SPEED-50);
  CascadeMoveRelative(100,127);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(2.9_in, DRIVE_SPEED-80);
  chassis.pid_wait();
  ClawContract(false);
  pros::delay(500);

  // Move to second stack
  chassis.pid_drive_set(-13_in, DRIVE_SPEED);
  chassis.pid_wait_quick();
  chassis.pid_turn_set(46_deg, TURN_SPEED);
  chassis.pid_wait_quick();

  // Grab second stack
  chassis.pid_drive_set(20_in, DRIVE_SPEED-50);
  chassis.pid_wait_quick();
  clawArm.move_relative(-2, 50);
  chassis.pid_drive_set(4_in, DRIVE_SPEED-90);
  chassis.pid_wait_quick();
  ClawContract(true);
  CascadeMoveRelative(-500, 127);
  clawArm.move_relative(-8, 50);
  chassis.pid_drive_set(6.5_in, DRIVE_SPEED-50);
  chassis.pid_wait_quick();

  // Turn and score second stack
  chassis.pid_turn_set(-180_deg, TURN_SPEED);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(10_in, DRIVE_SPEED-20);
  chassis.pid_wait_quick();
  CascadeMoveRelative(200,127);
  pros::delay(700);
  ClawContract(false);
  pros::delay(400);
  chassis.pid_drive_set(-4_in, DRIVE_SPEED);
  chassis.pid_wait();

  // Backup, turn, and move towards center
  chassis.pid_drive_set(-26_in, DRIVE_SPEED);
  chassis.pid_wait();
  chassis.pid_turn_set(90_deg, TURN_SPEED);
  chassis.pid_wait();
  chassis.pid_drive_set(-15_in, DRIVE_SPEED);
  chassis.pid_wait();
}

void skills_auto_V2(){
  // Center of field is 0, 0. 0 degrees faces other side of field.
  // ═════ Calibration ══════════════════════════════════════════
  chassis.pid_odom_behavior_set(ez::shortest);
  chassis.odom_xyt_set(-66_in, 0_in, -180_deg);
  ClawContract(true);

  // Flip toggle to red
  chassis.pid_drive_set(-6_in, 127);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(9_in, 127);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(-6_in, 127);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(10_in, 127);
  pros::delay(400);
  chassis.pid_drive_set(-15.3_in, 50);
  CascadeMoveRelative(-100,127);
  ClawArmMoveTo(CLAW_ARM_LOW);
  pros::delay(2000);
  //pros::delay(200);

  // Score preload
  chassis.pid_turn_set(90_deg, TURN_SPEED);
  chassis.pid_wait_quick();
  clawArm.move_relative(-24, 50);
  chassis.pid_drive_set(11.2_in, DRIVE_SPEED-50);
  CascadeMoveRelative(100,127);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(2.9_in, DRIVE_SPEED-80);
  chassis.pid_wait();
  ClawContract(false);
  pros::delay(500);

  // Move to second stack
  chassis.pid_drive_set(-13_in, DRIVE_SPEED);
  chassis.pid_wait_quick();
  chassis.pid_turn_set(46_deg, TURN_SPEED);
  chassis.pid_wait_quick();

  // Grab second stack
  chassis.pid_drive_set(20_in, DRIVE_SPEED-50);
  chassis.pid_wait_quick();
  clawArm.move_relative(-2, 50);
  chassis.pid_drive_set(4_in, DRIVE_SPEED-90);
  chassis.pid_wait_quick();
  ClawContract(true);
  CascadeMoveRelative(-500, 127);
  clawArm.move_relative(-8, 50);
  chassis.pid_drive_set(6.5_in, DRIVE_SPEED-50);
  chassis.pid_wait_quick();

  // Turn and score second stack
  chassis.pid_turn_set(-180_deg, TURN_SPEED);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(11_in, DRIVE_SPEED-20);
  chassis.pid_wait_quick();
  CascadeMoveRelative(200,127);
  pros::delay(500);
  ClawContract(false);
  pros::delay(300);
  chassis.pid_drive_set(-12_in, DRIVE_SPEED);
  chassis.pid_wait_quick();
  CascadeMoveRelative(300,127);

  // Grab third stack
  chassis.pid_turn_set(136_deg, TURN_SPEED);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(22.0_in, DRIVE_SPEED-30);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(1.5_in, DRIVE_SPEED-90);
  chassis.pid_wait_quick();
  ClawContract(true);
  pros::delay(200);
  CascadeMoveRelative(-900, 127);
  chassis.pid_drive_set(4_in, DRIVE_SPEED);
  chassis.pid_wait_quick_chain();
  chassis.pid_turn_set(-90_deg, TURN_SPEED);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(17_in, DRIVE_SPEED-80);
  chassis.pid_wait_quick();
  CascadeMoveRelative(400, 100);
  pros::delay(500);
  ClawContract(false);
  pros::delay(300);

  // Backup, turn, and move towards center
  chassis.pid_drive_set(-10_in, DRIVE_SPEED);
  chassis.pid_wait();
  chassis.pid_turn_set(-45_deg, TURN_SPEED);
  chassis.pid_wait();
  chassis.pid_drive_set(47_in, DRIVE_SPEED);
  chassis.pid_wait();
}

void driver_skills_start() {
  // Center of field is 0, 0. 0 degrees faces other side of field.
  // ═════ Calibration ══════════════════════════════════════════
  chassis.pid_odom_behavior_set(ez::shortest);
  chassis.odom_xyt_set(0_in, -66_in, -90_deg);
  ClawContract(true);

  // Flip toggle to red
  chassis.pid_drive_set(-6_in, 110);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(10_in, 127);
  pros::delay(400);
  chassis.pid_drive_set(-6_in, 110);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(10_in, 127);
  pros::delay(400);
  chassis.pid_drive_set(-14.9_in, 50);
  CascadeMoveRelative(-100,127);
  ClawArmMoveTo(CLAW_ARM_LOW);
  pros::delay(1500);

  // Score preload
  chassis.pid_turn_set(0_deg, TURN_SPEED);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(11_in, DRIVE_SPEED-50);
  CascadeMoveRelative(100,127);
  chassis.pid_wait_quick();
  chassis.pid_drive_set(2.25_in, DRIVE_SPEED-80);
  chassis.pid_wait();

}




///
// Drive Example
///
void drive_example() {
  // The first parameter is target inches
  // The second parameter is max speed the robot will drive at
  // The third parameter is a boolean (true or false) for enabling/disabling a slew at the start of drive motions
  // for slew, only enable it when the drive distance is greater than the slew distance + a few inches

  chassis.pid_drive_set(24_in, DRIVE_SPEED, true);
  chassis.pid_wait();

  chassis.pid_drive_set(-12_in, DRIVE_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(-12_in, DRIVE_SPEED);
  chassis.pid_wait();
}

///
// Turn Example
///
void turn_example() {
  // The first parameter is the target in degrees
  // The second parameter is max speed the robot will drive at

  chassis.pid_turn_set(90_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.pid_turn_set(45_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.pid_turn_set(0_deg, TURN_SPEED);
  chassis.pid_wait();
}

///
// Combining Turn + Drive
///
void drive_and_turn() {
  chassis.pid_drive_set(24_in, DRIVE_SPEED, true);
  chassis.pid_wait();

  chassis.pid_turn_set(45_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.pid_turn_set(-45_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.pid_turn_set(0_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(-24_in, DRIVE_SPEED, true);
  chassis.pid_wait();
}

///
// Wait Until and Changing Max Speed
///
void wait_until_change_speed() {
  // pid_wait_until will wait until the robot gets to a desired position

  // When the robot gets to 6 inches slowly, the robot will travel the remaining distance at full speed
  chassis.pid_drive_set(24_in, 30, true);
  chassis.pid_wait_until(6_in);
  chassis.pid_speed_max_set(DRIVE_SPEED);  // After driving 6 inches at 30 speed, the robot will go the remaining distance at DRIVE_SPEED
  chassis.pid_wait();

  chassis.pid_turn_set(45_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.pid_turn_set(-45_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.pid_turn_set(0_deg, TURN_SPEED);
  chassis.pid_wait();

  // When the robot gets to -6 inches slowly, the robot will travel the remaining distance at full speed
  chassis.pid_drive_set(-24_in, 30, true);
  chassis.pid_wait_until(-6_in);
  chassis.pid_speed_max_set(DRIVE_SPEED);  // After driving 6 inches at 30 speed, the robot will go the remaining distance at DRIVE_SPEED
  chassis.pid_wait();
}

///
// Swing Example
///
void swing_example() {
  // The first parameter is ez::LEFT_SWING or ez::RIGHT_SWING
  // The second parameter is the target in degrees
  // The third parameter is the speed of the moving side of the drive
  // The fourth parameter is the speed of the still side of the drive, this allows for wider arcs

  chassis.pid_swing_set(ez::LEFT_SWING, 45_deg, SWING_SPEED, 45);
  chassis.pid_wait();

  chassis.pid_swing_set(ez::RIGHT_SWING, 0_deg, SWING_SPEED, 45);
  chassis.pid_wait();

  chassis.pid_swing_set(ez::RIGHT_SWING, 45_deg, SWING_SPEED, 45);
  chassis.pid_wait();

  chassis.pid_swing_set(ez::LEFT_SWING, 0_deg, SWING_SPEED, 45);
  chassis.pid_wait();
}

///
// Motion Chaining
///
void motion_chaining() {
  // Motion chaining is where motions all try to blend together instead of individual movements.
  // This works by exiting while the robot is still moving a little bit.
  // To use this, replace pid_wait with pid_wait_quick_chain.
  chassis.pid_drive_set(24_in, DRIVE_SPEED, true);
  chassis.pid_wait();

  chassis.pid_turn_set(45_deg, TURN_SPEED);
  chassis.pid_wait_quick_chain();

  chassis.pid_turn_set(-45_deg, TURN_SPEED);
  chassis.pid_wait_quick_chain();

  chassis.pid_turn_set(0_deg, TURN_SPEED);
  chassis.pid_wait();

  // Your final motion should still be a normal pid_wait
  chassis.pid_drive_set(-24_in, DRIVE_SPEED, true);
  chassis.pid_wait();
}

///
// Auto that tests everything
///
void combining_movements() {
  chassis.pid_drive_set(24_in, DRIVE_SPEED, true);
  chassis.pid_wait();

  chassis.pid_turn_set(45_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.pid_swing_set(ez::RIGHT_SWING, -45_deg, SWING_SPEED, 45);
  chassis.pid_wait();

  chassis.pid_turn_set(0_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(-24_in, DRIVE_SPEED, true);
  chassis.pid_wait();
}

///
// Interference example
///
void tug(int attempts) {
  for (int i = 0; i < attempts - 1; i++) {
    // Attempt to drive backward
    printf("i - %i", i);
    chassis.pid_drive_set(-12_in, 127);
    chassis.pid_wait();

    // If failsafed...
    if (chassis.interfered) {
      chassis.drive_sensor_reset();
      chassis.pid_drive_set(-2_in, 20);
      pros::delay(1000);
    }
    // If the robot successfully drove back, return
    else {
      return;
    }
  }
}

// If there is no interference, the robot will drive forward and turn 90 degrees.
// If interfered, the robot will drive forward and then attempt to drive backward.
void interfered_example() {
  chassis.pid_drive_set(24_in, DRIVE_SPEED, true);
  chassis.pid_wait();

  if (chassis.interfered) {
    tug(3);
    return;
  }

  chassis.pid_turn_set(90_deg, TURN_SPEED);
  chassis.pid_wait();
}

///
// Odom Drive PID
///
void odom_drive_example() {
  // This works the same as pid_drive_set, but it uses odom instead!
  // You can replace pid_drive_set with pid_odom_set and your robot will
  // have better error correction.

  chassis.pid_odom_set(24_in, DRIVE_SPEED, true);
  chassis.pid_wait();

  chassis.pid_odom_set(-12_in, DRIVE_SPEED);
  chassis.pid_wait();

  chassis.pid_odom_set(-12_in, DRIVE_SPEED);
  chassis.pid_wait();
}

///
// Odom Pure Pursuit
///
void odom_pure_pursuit_example() {
  // Drive to 0, 30 and pass through 6, 10 and 0, 20 on the way, with slew
  chassis.pid_odom_set({{{6_in, 10_in}, fwd, DRIVE_SPEED},
                        {{0_in, 20_in}, fwd, DRIVE_SPEED},
                        {{0_in, 30_in}, fwd, DRIVE_SPEED}},
                       true);
  chassis.pid_wait();

  // Drive to 0, 0 backwards
  chassis.pid_odom_set({{0_in, 0_in}, rev, DRIVE_SPEED},
                       true);
  chassis.pid_wait();
}

///
// Odom Pure Pursuit Wait Until
///
void odom_pure_pursuit_wait_until_example() {
  chassis.pid_odom_set({{{0_in, 24_in}, fwd, DRIVE_SPEED},
                        {{12_in, 24_in}, fwd, DRIVE_SPEED},
                        {{24_in, 24_in}, fwd, DRIVE_SPEED}},
                       true);
  chassis.pid_wait_until_index(1);  // Waits until the robot passes 12, 24
  // Intake.move(127);  // Set your intake to start moving once it passes through the second point in the index
  chassis.pid_wait();
  // Intake.move(0);  // Turn the intake off
}

///
// Odom Boomerang
///
void odom_boomerang_example() {
  chassis.pid_odom_set({{0_in, 24_in, 45_deg}, fwd, DRIVE_SPEED},
                       true);
  chassis.pid_wait();

  chassis.pid_odom_set({{0_in, 0_in, 0_deg}, rev, DRIVE_SPEED},
                       true);
  chassis.pid_wait();
}

///
// Odom Boomerang Injected Pure Pursuit
///
void odom_boomerang_injected_pure_pursuit_example() {
  chassis.pid_odom_set({{{0_in, 24_in, 45_deg}, fwd, DRIVE_SPEED},
                        {{12_in, 24_in}, fwd, DRIVE_SPEED},
                        {{24_in, 24_in}, fwd, DRIVE_SPEED}},
                       true);
  chassis.pid_wait();

  chassis.pid_odom_set({{0_in, 0_in, 0_deg}, rev, DRIVE_SPEED},
                       true);
  chassis.pid_wait();
}

///
// Calculate the offsets of your tracking wheels
///
void measure_offsets() {
  // Number of times to test
  int iterations = 10;

  // Our final offsets
  double l_offset = 0.0, r_offset = 0.0, b_offset = 0.0, f_offset = 0.0;

  // Reset all trackers if they exist
  if (chassis.odom_tracker_left != nullptr) chassis.odom_tracker_left->reset();
  if (chassis.odom_tracker_right != nullptr) chassis.odom_tracker_right->reset();
  if (chassis.odom_tracker_back != nullptr) chassis.odom_tracker_back->reset();
  if (chassis.odom_tracker_front != nullptr) chassis.odom_tracker_front->reset();
  
  for (int i = 0; i < iterations; i++) {
    // Reset pid targets and get ready for running an auton
    chassis.pid_targets_reset();
    chassis.drive_imu_reset();
    chassis.drive_sensor_reset();
    chassis.drive_brake_set(MOTOR_BRAKE_HOLD);
    chassis.odom_xyt_set(0_in, 0_in, 0_deg);
    double imu_start = chassis.odom_theta_get();
    double target = i % 2 == 0 ? 90 : 270;  // Switch the turn target every run from 270 to 90

    // Turn to target at half power
    chassis.pid_turn_set(target, 63, ez::raw);
    chassis.pid_wait();
    pros::delay(250);

    // Calculate delta in angle
    double t_delta = util::to_rad(fabs(util::wrap_angle(chassis.odom_theta_get() - imu_start)));

    // Calculate delta in sensor values that exist
    double l_delta = chassis.odom_tracker_left != nullptr ? chassis.odom_tracker_left->get() : 0.0;
    double r_delta = chassis.odom_tracker_right != nullptr ? chassis.odom_tracker_right->get() : 0.0;
    double b_delta = chassis.odom_tracker_back != nullptr ? chassis.odom_tracker_back->get() : 0.0;
    double f_delta = chassis.odom_tracker_front != nullptr ? chassis.odom_tracker_front->get() : 0.0;

    // Calculate the radius that the robot traveled
    l_offset += l_delta / t_delta;
    r_offset += r_delta / t_delta;
    b_offset += b_delta / t_delta;
    f_offset += f_delta / t_delta;
  }

  // Average all offsets
  l_offset /= iterations;
  r_offset /= iterations;
  b_offset /= iterations;
  f_offset /= iterations;

  // Set new offsets to trackers that exist
  if (chassis.odom_tracker_left != nullptr) chassis.odom_tracker_left->distance_to_center_set(l_offset);
  if (chassis.odom_tracker_right != nullptr) chassis.odom_tracker_right->distance_to_center_set(r_offset);
  if (chassis.odom_tracker_back != nullptr) chassis.odom_tracker_back->distance_to_center_set(b_offset);
  if (chassis.odom_tracker_front != nullptr) chassis.odom_tracker_front->distance_to_center_set(f_offset);
}

