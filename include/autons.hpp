#pragma once

void default_constants();

void loader_1_odom();
void loader_2_odom();
void nonloader_1_odom();
void nonloader_2_odom();
void skills_1_odom();

void loader_1();
void loader_2();
void nonloader_1();
void nonloader_2();
void skills_auto_V1();
void skills_auto_V2();
void driver_skills_start();


void drive_example();
void turn_example();
void drive_and_turn();
void wait_until_change_speed();
void swing_example();
void motion_chaining();
void combining_movements();
void interfered_example();
void odom_drive_example();
void odom_pure_pursuit_example();
void odom_pure_pursuit_wait_until_example();
void odom_boomerang_example();
void odom_boomerang_injected_pure_pursuit_example();
void measure_offsets();


//function to move each half of the drivetrain independently
void drive_set(int left, int right);