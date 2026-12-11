#include "main.h"
#include "subsystems.hpp"

/////
// For installation, upgrading, documentations, and tutorials, check out our website!
// https://ez-robotics.github.io/EZ-Template/
/////

// These are out of 127
const int DRIVE_SPEED = 127;
const int TURN_SPEED = 127;
const int SWING_SPEED = 110;

///
// Constants
///
void default_constants() {
  // P, I, D, and Start I
  chassis.pid_drive_constants_set(20.0, 0.0, 100.0);         // Fwd/rev constants, used for odom and non odom motions
  chassis.pid_heading_constants_set(11.0, 0.0, 20.0);        // Holds the robot straight while going forward without odom
  chassis.pid_turn_constants_set(3.0, 0.05, 20.0, 15.0);     // Turn in place constants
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
  chassis.pid_drive_chain_constant_set(1_in);  // small so chained drives still go almost the full distance

  // Slew constants
  chassis.slew_turn_constants_set(3_deg, 70);
  chassis.slew_drive_constants_set(3_in, 70);
  chassis.slew_swing_constants_set(3_in, 80);

  // The amount that turns are prioritized over driving in odom motions
  // - if you have tracking wheels, you can run this higher.  1.0 is the max
  chassis.odom_turn_bias_set(0.9);

  chassis.odom_look_ahead_set(7_in);           // This is how far ahead in the path the robot looks at
  chassis.odom_boomerang_distance_set(16_in);  // This sets the maximum distance away from target that the carrot point can be
  chassis.odom_boomerang_dlead_set(0.625);     // This handles how aggressive the end of boomerang motions are

  chassis.pid_angle_behavior_set(ez::shortest);  // Changes the default behavior for turning, this defaults it to the shortest path there
}

///
// Drive Example
///
void basic_auton() { //intake, lift up, drive forward, turn left, drive forward, lift down, open claw
  //intake at full speed until the drop
  setClawIntake(127);

  //lift up 3 motor rotations while driving forward 12 inches
  lift_motors.move_relative(-1080, 600); // -1080 degrees = 3 rotations up, 600 = full speed, stops and holds on its own
  chassis.pid_drive_set(12_in, DRIVE_SPEED, false);
  chassis.pid_wait_quick_chain();

  //turn left
  chassis.pid_turn_set(-90_deg, TURN_SPEED);
  chassis.pid_wait_quick_chain();

  //drive forward 12 inches
  chassis.pid_drive_set(12_in, DRIVE_SPEED, false);
  chassis.pid_wait(); // full stop so the drop is in the right spot

  //lower the lift back down the 3 rotations
  lift_motors.move_relative(1080, 600); // 1080 degrees = 3 rotations down
  pros::delay(400); // time for the lift to get down

  //open the claw so the cone drops (opposite of the intake direction at the start)
  setClawIntake(-127);
  pros::delay(250);
  setClawIntake(0); // stop and hold open
}



void theoretical_auton() { //basic auton plus the match loader route
  //close the claw while driving forward 12 inches
  setClawIntake(-127);
  chassis.pid_drive_set(12_in, DRIVE_SPEED, false);
  chassis.pid_wait_quick_chain();
  setClawIntake(-30); // light grip so it stays closed

  //turn left
  chassis.pid_turn_set(-90_deg, TURN_SPEED);
  chassis.pid_wait_quick_chain();

  //drive forward 12 inches
  chassis.pid_drive_set(12_in, DRIVE_SPEED, false);
  chassis.pid_wait(); // full stop so the drop is in the right spot

  //open the claw
  setClawIntake(127);
  pros::delay(250);
  setClawIntake(0); // stop and hold open

  chassis.pid_drive_set( -12_in, DRIVE_SPEED, false);
  chassis.pid_wait_quick_chain();

  chassis.pid_turn_set(-32_deg, TURN_SPEED); // 58 - 90 for the new start
  chassis.pid_wait_quick_chain();

  chassis.pid_drive_set( 20_in, DRIVE_SPEED, false);
  chassis.pid_wait_quick_chain();

  chassis.pid_turn_set(58_deg, TURN_SPEED); // -32 + 90
  chassis.pid_wait_quick_chain();

  chassis.pid_drive_set(20_in, DRIVE_SPEED, false);
  chassis.pid_wait_quick_chain();

  chassis.pid_turn_set(148_deg, TURN_SPEED); // 58 + 90
  chassis.pid_wait_quick_chain();

  chassis.pid_drive_set(20_in, DRIVE_SPEED, false);
  chassis.pid_wait_quick_chain();

  chassis.pid_turn_set(58_deg, TURN_SPEED); // 148 - 90
  chassis.pid_wait_quick_chain();

  chassis.pid_drive_set(5_in, DRIVE_SPEED, false);
  chassis.pid_wait_quick_chain();

  chassis.pid_drive_set(-5_in, DRIVE_SPEED, false);
  chassis.pid_wait_quick_chain();

  chassis.pid_turn_set(148_deg, TURN_SPEED); // 58 + 90
  chassis.pid_wait_quick_chain();

  chassis.pid_drive_set(5_in,DRIVE_SPEED, false);
  chassis.pid_wait(); // full stop at the match loader

  // activate claw shit here like intake the stuff from match loader before driving back to put stuff in
  setClawIntake(-127); // close claw on the cone
  pros::delay(250);
  setClawIntake(-30);  // light grip so it stays closed

  // then here drive backwards to place thingy to put cone
  chassis.pid_drive_set(-5_in, DRIVE_SPEED, false);
  chassis.pid_wait_quick_chain();

  chassis.pid_turn_set(238_deg, TURN_SPEED); // 148 + 90
  chassis.pid_wait_quick_chain();

  chassis.pid_drive_set(5_in, DRIVE_SPEED, false);
  chassis.pid_wait(); // full stop at the scoring spot

  //raise lift to get ready to put cone down
  setLift(-127);       // lift up
  pros::delay(1000);
  setLift(0);          // stop and hold

  //lower lift to put cone down
  setLift(127);        // lift down
  pros::delay(1000);
  setLift(0);          // stop and hold

  setClawIntake(127);  // open claw to let go of the cone
  pros::delay(250);
  setClawIntake(0);    // stop and hold open

  //here do inverse to get back to match loader
  chassis.pid_drive_set(-5_in, DRIVE_SPEED, false); // undo the 5 inch drive
  chassis.pid_wait_quick_chain();

  chassis.pid_turn_set(148_deg, TURN_SPEED); // turn back to face the match loader
  chassis.pid_wait_quick_chain();

  chassis.pid_drive_set(5_in, DRIVE_SPEED, false);  // drive back into the match loader
  chassis.pid_wait();
}





void blue_single_flip() {
  //close the claw while driving forward 12 inches
  setClawIntake(-127);
  chassis.pid_drive_set(12_in, DRIVE_SPEED, false);
  chassis.pid_wait_quick_chain();
  setClawIntake(-30); // light grip so it stays closed

  //turn left
  chassis.pid_turn_set(-90_deg, TURN_SPEED);
  chassis.pid_wait_quick_chain();

  //drive forward 12 inches
  chassis.pid_drive_set(12_in, DRIVE_SPEED, false);
  chassis.pid_wait(); // full stop so the drop is in the right spot

  //open the claw
  setClawIntake(127);
  pros::delay(250);
  setClawIntake(0); // stop and hold open

  //back up, then turn around so the front faces the wall
  chassis.pid_drive_set(-6_in, DRIVE_SPEED, false);
  chassis.pid_wait_quick_chain();
  chassis.pid_turn_set(90_deg, TURN_SPEED);
  chassis.pid_wait_quick_chain();

  //drive forward into the wall at full speed to flip the toggle
  chassis.drive_mode_set(ez::DISABLE); // turn off PID so it doesnt fight the push
  chassis.drive_set(127, 127);
  pros::delay(600); // long enough to reach the wall
  chassis.drive_set(0, 0);
}


///
// Combining Turn + Drive
///
void red_double_flip() {
  //close the claw while driving forward 12 inches
  setClawIntake(-127);
  chassis.pid_drive_set(12_in, DRIVE_SPEED, false);
  chassis.pid_wait_quick_chain();
  setClawIntake(-30); // light grip so it stays closed

  //turn left
  chassis.pid_turn_set(-90_deg, TURN_SPEED);
  chassis.pid_wait_quick_chain();

  //drive forward 12 inches
  chassis.pid_drive_set(12_in, DRIVE_SPEED, false);
  chassis.pid_wait(); // full stop so the drop is in the right spot

  //open the claw
  setClawIntake(127);
  pros::delay(250);
  setClawIntake(0); // stop and hold open

  //back up, then turn around so the front faces the wall
  chassis.pid_drive_set(-6_in, DRIVE_SPEED, false);
  chassis.pid_wait_quick_chain();
  chassis.pid_turn_set(90_deg, TURN_SPEED);
  chassis.pid_wait_quick_chain();

  //drive forward into the wall at full speed to flip the toggle
  chassis.drive_mode_set(ez::DISABLE); // turn off PID so it doesnt fight the push
  chassis.drive_set(127, 127);
  pros::delay(600); // long enough to reach the wall
  chassis.drive_set(0, 0);

  //back off the wall 12 inches
  chassis.pid_drive_set(-12_in, DRIVE_SPEED, false);
  chassis.pid_wait_quick_chain();

  //drive forward into the wall again at full speed for the second flip
  chassis.drive_mode_set(ez::DISABLE);
  chassis.drive_set(127, 127);
  pros::delay(400); // long enough to go 12 inches and hit the wall
  chassis.drive_set(0, 0);
//
//  //Change in drive motion from working code, if this messes up delete from here to next comment
//  chassis.pid_drive_set(-12_in, DRIVE_SPEED, true);
//  chassis.pid_wait();
//
//  chassis.pid_drive_set(12_in, DRIVE_SPEED, true);
//  chassis.pid_wait_quick_chain();
//
//  //End of change
//  chassis.pid_drive_set(17_in, 40, true);
//  chassis.pid_wait();
//  setClawIntake(-127);
//  pros::delay(2600);
//  setLift(127);
//  pros::delay(50);
//  setLift(0);
//  chassis.pid_drive_set(-17_in, DRIVE_SPEED, true);
//  chassis.pid_wait();
//  toggleCleaver();
//  setClawIntake(0);
//
//  //Stage 2 (getting to far side of right long goal and scoring)
//  chassis.pid_turn_set(90_deg, TURN_SPEED);
//  chassis.pid_wait();
//
//  chassis.pid_drive_set(12_in, DRIVE_SPEED, true);
//  chassis.pid_wait();
//
//  chassis.pid_turn_set(0_deg, TURN_SPEED);
//  chassis.pid_wait();
//
//  chassis.pid_drive_set(85_in, 100, true);
//  chassis.pid_wait();
//
//  chassis.pid_turn_set(270_deg, TURN_SPEED); 
//  chassis.pid_wait();
//
//  chassis.pid_drive_set(13_in, DRIVE_SPEED, true);
//  chassis.pid_wait();
//
//  chassis.pid_turn_set(0_deg, TURN_SPEED);
//  chassis.pid_wait();
//
//  chassis.pid_drive_set(-17_in, 75, true);
//  chassis.pid_wait();
//
//  setClawIntake(-127);
//  setLift(127);
//  pros::delay(3000);
//  setLift(0);
//  setClawIntake(0);
//  toggleCleaver();
//
//  //Stage 3 (getting far right loader and scoring)
//  chassis.pid_drive_set(29_in, 30, true);
//  chassis.pid_wait();
//
//  setClawIntake(-127);
//  pros::delay(500);
//  setClawIntake(0);
//  chassis.pid_drive_set(-30_in, 75, true);
//  toggleCleaver();
//  chassis.pid_wait();
//  
//  setClawIntake(-127);
//  setLift(127);
//  pros::delay(2000);
//  setLift(0);
//  setClawIntake(0);
//  
//
//  //Stage 4 (going to left side and getting left far loader) 
//  //edit to get a clump otw to right side once rest of code b4 this is working
//  chassis.pid_drive_set(16_in, 60, true);
//  chassis.pid_wait();
//  chassis.pid_turn_set(270_deg, TURN_SPEED);
//  chassis.pid_wait();
//  chassis.pid_drive_set(96_in, 100, true);
//  chassis.pid_wait();
//  chassis.pid_turn_set(0_deg, TURN_SPEED);
//  chassis.pid_wait();
//  toggleCleaver();
//  //Change in drive motion from working code, if this messes up delete from here to next comment
//  chassis.pid_drive_set(-16_in, DRIVE_SPEED, true);
//  chassis.pid_wait();
//  //edit to score clump on goal once rest of code b4 this is working
//  /*
//  setClawIntake(-127);
//  setLift(127);
//  pros::delay(3000);
//  setLift(0);
//  setClawIntake(0);
//  */
//  chassis.pid_drive_set(16_in, DRIVE_SPEED, true);
//  chassis.pid_wait();
//  //End of change
//  setClawIntake(-127);
//  chassis.pid_drive_set(28_in, 50, true);
//  chassis.pid_wait();
//  pros::delay(3000); 
//  setLift(127);
//  pros::delay(50);
//  setLift(0);
//  setClawIntake(0);
//  chassis.pid_drive_set(-20_in, DRIVE_SPEED, true);
//  chassis.pid_wait();
//  toggleCleaver();
//
//  //Stage 5 (getting to close side of left long goal and scoring)
//  chassis.pid_turn_set(270_deg, TURN_SPEED);
//  chassis.pid_wait();
//  chassis.pid_drive_set(12_in, 100, true); 
//  chassis.pid_wait();
//  chassis.pid_turn_set(180_deg, TURN_SPEED); 
//  chassis.pid_wait();
//  chassis.pid_drive_set(80_in, 80, true); 
//  chassis.pid_wait();
//  chassis.pid_turn_set(90_deg, TURN_SPEED);
//  chassis.pid_wait();
//  chassis.pid_drive_set(10_in, DRIVE_SPEED, true);
//  chassis.pid_wait();
//  chassis.pid_turn_set(180_deg, TURN_SPEED);
//  chassis.pid_wait();
//  chassis.pid_drive_set(-14_in, 90, true);
//  chassis.pid_wait();
//  setClawIntake(-127);
//  setLift(127);
//  pros::delay(2000); 
//  setLift(0);
//  setClawIntake(0);
//  toggleCleaver();
//
//  //Stage 6 (getting close left loader and scoring)
//  chassis.pid_drive_set(29_in, 50, true);
//  chassis.pid_wait();
//  setClawIntake(-127);
//  pros::delay(3000);
//  setClawIntake(0);
//  chassis.pid_drive_set(-30_in, 75, true);
//  chassis.pid_wait();
//  setClawIntake(-127);
//  setLift(127);
//  pros::delay(2500);
//  setLift(0);
//  setClawIntake(0);
//  toggleCleaver();
//
//  //Stage 7 (parking) commented out to protect bot from agressive testing, uncomment when ready to test parking
//  /*
//  chassis.pid_drive_set(6_in, DRIVE_SPEED, true);
//  chassis.pid_wait();
//  chassis.pid_turn_set(90_deg, TURN_SPEED);
//  chassis.pid_wait();
//  chassis.pid_drive_set(48_in, DRIVE_SPEED, true);
//  chassis.pid_wait();
//  chassis.pid_turn_set(180_deg, TURN_SPEED);
//  chassis.pid_wait();
//  setClawIntake(-127);
//  chassis.pid_drive_set(40_in, 127, true);
//  chassis.pid_wait();
//  chassis.pid_drive_set(10_in, 80, true);
//  chassis.pid_wait();
//  pros::delay(4000);
//  setClawIntake(0);
//  */
//  //Stage 7 redo (hopefully parking better)commented out for now to not interfere with testing other stages
///*
//  chassis.pid_drive_set(6_in, DRIVE_SPEED, true);
//  chassis.pid_wait();
//  chassis.pid_turn_set(90_deg, TURN_SPEED);
//  chassis.pid_wait();
//  chassis.pid_drive_set(20_in, DRIVE_SPEED, true);
//  chassis.pid_wait();
//  chassis.pid_turn_set(160_deg, TURN_SPEED);
//  chassis.pid_wait();
//  chassis.pid_drive_set(5_in, DRIVE_SPEED, true);
//  chassis.pid_wait();
//  chassis.pid_turn_set(130_deg, TURN_SPEED);
//  chassis.pid_wait();
//  chassis.pid_drive_set(5_in, DRIVE_SPEED, true);
//  chassis.pid_wait();
//  chassis.pid_turn_set(90_deg, TURN_SPEED);
//  chassis.pid_wait();
//  setClawIntake(-127);
//  chassis.pid_drive_set(40_in, DRIVE_SPEED, true);
//  chassis.pid_wait();
//  pros::delay(4000);
//  setClawIntake(0);
//*/
//
//
}

///
// Wait Until and Changing Max Speed
///
void backup() {
// //this is driving forward and stopping as a back up per draykes request
//
// chassis.pid_drive_set(3_in, DRIVE_SPEED, true);
// chassis.pid_wait();
}

void bs(){
//  setLift(-127);
//  pros::delay(2000);
//  setLift(0);
//  chassis.pid_wait();
}
///
// Swing Example
///
void sw() {
// 
//
//  chassis.pid_swing_set(ez::LEFT_SWING, 45_deg, SWING_SPEED, 45);
//  chassis.pid_wait();
//
//  chassis.pid_swing_set(ez::RIGHT_SWING, 0_deg, SWING_SPEED, 45);
//  chassis.pid_wait();
//
//  chassis.pid_swing_set(ez::RIGHT_SWING, 45_deg, SWING_SPEED, 45);
//  chassis.pid_wait();
//
//  chassis.pid_swing_set(ez::LEFT_SWING, 0_deg, SWING_SPEED, 45);
//  chassis.pid_wait();
}

///
// PID Test
///
void pid_test() {
//  // Simple test: drive 10 inches forward, wait, turn 360 degrees
//  chassis.pid_drive_set(20_in, DRIVE_SPEED, true);
//  chassis.pid_wait();
//  
//  pros::delay(2000); // Wait 2 seconds so you can measure the distance
//  
//  // Turn 360 degrees - should end up facing the same direction
//  chassis.pid_turn_set(180_deg, TURN_SPEED);
//  chassis.pid_wait();
//  
//   // Wait 2 seconds so you can see the final heading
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

// . . .
// Make your own autonomous functions here!
// . . .