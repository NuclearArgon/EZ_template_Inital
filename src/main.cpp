#include "main.h"

/////
// For installation, upgrading, documentations, and tutorials, check out our website!
// https://ez-robotics.github.io/EZ-Template/
/////

// Chassis constructor
ez::Drive chassis(
    // These are your drive motors, the first motor is used for sensing!
    {-9, -10},     // Left Chassis Ports (negative port will reverse it!)
    {19, 20},        // Right Chassis Ports (negative port will reverse it!)

    11,      // IMU Port
    3.25,  // Wheel Diameter (Remember, 4" wheels without screw holes are actually 4.125!)
    360);   // Wheel RPM = cartridge * (motor gear / wheel gear)

// Uncomment the trackers you're using here!
// - `8` and `9` are smart ports (making these negative will reverse the sensor)
//  - you should get positive values on the encoders going FORWARD and RIGHT
// - `2.75` is the wheel diameters
// - `4.0` is the distance from the center of thse wheel to the center of the robot
// ez::tracking_wheel horiz_tracker(8, 2.75, 4.0);  // This tracking wheel is perpendicular to the drive wheels
// ez::tracking_wheel vert_tracker(9, 2.75, 4.0);   // This tracking wheel is parallel to the drive wheels

/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */
void initialize() {
  // Print our branding over your terminal :D
  ez::ez_template_print();

  pros::delay(500);  // Stop the user from doing anything while legacy ports configure

  // Look at your horizontal tracking wheel and decide if it's in front of the midline of your robot or behind it
  //  - change `back` to `front` if the tracking wheel is in front of the midline
  //  - ignore this if you aren't using a horizontal tracker
  // chassis.odom_tracker_back_set(&horiz_tracker);
  // Look at your vertical tracking wheel and decide if it's to the left or right of the center of the robot
  //  - change `left` to `right` if the tracking wheel is to the right of the centerline
  //  - ignore this if you aren't using a vertical tracker
  // chassis.odom_tracker_left_set(&vert_tracker);

  // Configure your chassis controls
  chassis.opcontrol_curve_buttons_toggle(false);  // Off because right arrow is the toggle blocker
  chassis.opcontrol_drive_activebrake_set(0.0);   // Sets the active brake kP. We recommend ~2.  0 will disable.
  chassis.opcontrol_drive_reverse_set(true);      // Keeps the sticks driving the same way, since positive is forward in autons
  chassis.opcontrol_curve_default_set(0.0, 0.0);  // Defaults for curve. If using tank, only the first parameter is used. (Comment this line out if you have an SD card!)

  // Set the drive to your own constants from autons.cpp!
  default_constants();

  lift_motors.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD); // lift stays where it stops (auton and driver)
  clawintake_motor.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);  // claw stays where it stops (auton and driver)

  // These are already defaulted to these buttons, but you can change the left/right curve buttons here!
  // chassis.opcontrol_curve_buttons_left_set(pros::E_CONTROLLER_DIGITAL_LEFT, pros::E_CONTROLLER_DIGITAL_RIGHT);  // If using tank, only the left side is used.
  // chassis.opcontrol_curve_buttons_right_set(pros::E_CONTROLLER_DIGITAL_Y, pros::E_CONTROLLER_DIGITAL_A);

  // Autonomous Selector using LLEMU
  ez::as::auton_selector.autons_add({
      {"Basic Auton\n\nClose claw, drive forward, open claw", basic_auton},
      {"Theoretical Auton\n\nBasic auton plus match loader route", theoretical_auton},
      {"Blue Single Flip", blue_single_flip},
      {"Red Double Flip", red_double_flip},
      {"PID Test\n\nTesting drive 10in + turn 360deg", pid_test},
      {"Basic drive forward\n\nThis is back up if they have good auto I guess?", backup},
      {"Backup Skills\n\nThis is The back up for skills", bs},
      {"Solo Win Point\n\nSolo Auton Win Point", sw},


  });

  // Initialize chassis and auton selector
  chassis.initialize();
  ez::as::initialize();
  master.rumble(chassis.drive_imu_calibrated() ? "." : "---");
}

/**
 * Runs while the robot is in the disabled state of Field Management System or
 * the VEX Competition Switch, following either autonomous or opcontrol. When
 * the robot is enabled, this task will exit.
 */
void disabled() {
  // . . .
}

/**
 * Runs after initialize(), and before autonomous when connected to the Field
 * Management System or the VEX Competition Switch. This is intended for
 * competition-specific initialization routines, such as an autonomous selector
 * on the LCD.
 *
 * This task will exit when the robot is enabled and autonomous or opcontrol
 * starts.
 */
void competition_initialize() {
  // . . .
}

/**
 * Runs the user autonomous code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the autonomous
 * mode. Alternatively, this function may be called in initialize or opcontrol
 * for non-competition testing purposes.
 *
 * If the robot is disabled or communications is lost, the autonomous task
 * will be stopped. Re-enabling the robot will restart the task, not re-start it
 * from where it left off.
 */
void autonomous() {
  chassis.pid_targets_reset();                // Resets PID targets to 0
  chassis.drive_imu_reset();                  // Reset gyro position to 0
  chassis.drive_sensor_reset();               // Reset drive sensors to 0
  chassis.odom_xyt_set(0_in, 0_in, 0_deg);    // Set the current position, you can start at a specific position with this
  chassis.drive_brake_set(MOTOR_BRAKE_HOLD);  // Set motors to hold.  This helps autonomous consistency

  /*
  Odometry and Pure Pursuit are not magic

  It is possible to get perfectly consistent results without tracking wheels,
  but it is also possible to have extremely inconsistent results without tracking wheels.
  When you don't use tracking wheels, you need to:
   - avoid wheel slip
   - avoid wheelies
   - avoid throwing momentum around (super harsh turns, like in the example below)
  You can do cool curved motions, but you have to give your robot the best chance
  to be consistent
  */

  ez::as::auton_selector.selected_auton_call();  // Calls selected auton from autonomous selector
}

/**
 * Simplifies printing tracker values to the brain screen
 */
void screen_print_tracker(ez::tracking_wheel *tracker, std::string name, int line) {
  std::string tracker_value = "", tracker_width = "";
  // Check if the tracker exists
  if (tracker != nullptr) {
    tracker_value = name + " tracker: " + util::to_string_with_precision(tracker->get());             // Make text for the tracker value
    tracker_width = "  width: " + util::to_string_with_precision(tracker->distance_to_center_get());  // Make text for the distance to center
  }
  ez::screen_print(tracker_value + tracker_width, line);  // Print final tracker text
}

/**
 * Ez screen task
 * Adding new pages here will let you view them during user control or autonomous
 * and will help you debug problems you're having
 */
void ez_screen_task() {
  while (true) {
    // Only run this when not connected to a competition switch
    if (!pros::competition::is_connected()) {
      // Blank page for odom debugging
      if (chassis.odom_enabled() && !chassis.pid_tuner_enabled()) {
        // If we're on the first blank page...
        if (ez::as::page_blank_is_on(0)) {
          // Display X, Y, and Theta
          ez::screen_print("x: " + util::to_string_with_precision(chassis.odom_x_get()) +
                               "\ny: " + util::to_string_with_precision(chassis.odom_y_get()) +
                               "\na: " + util::to_string_with_precision(chassis.odom_theta_get()),
                           1);  // Don't override the top Page line

          // Display all trackers that are being used
          screen_print_tracker(chassis.odom_tracker_left, "l", 4);
          screen_print_tracker(chassis.odom_tracker_right, "r", 5);
          screen_print_tracker(chassis.odom_tracker_back, "b", 6);
          screen_print_tracker(chassis.odom_tracker_front, "f", 7);
        }
      }
    }

    // Remove all blank pages when connected to a comp switch
    else {
      if (ez::as::page_blank_amount() > 0)
        ez::as::page_blank_remove_all();
    }

    pros::delay(ez::util::DELAY_TIME);
  }
}
pros::Task ezScreenTask(ez_screen_task);

/**
 * Gives you some extras to run in your opcontrol:
 * - run your autonomous routine in opcontrol by pressing UP and A
 *   - to prevent this from accidentally happening at a competition, this
 *     is only enabled when you're not connected to competition control.
 * - gives you a GUI to change your PID values live by pressing X
 */
void ez_template_extras() {
  // Only run this when not connected to a competition switch
  if (!pros::competition::is_connected()) {
    // PID Tuner
    // - after you find values that you're happy with, you'll have to set them in auton.cpp

    // Enable / Disable PID Tuner
    //  When enabled:
    //  * use A and Y to increment / decrement the constants
    //  * use the arrow keys to navigate the constants
    if (master.get_digital_new_press(DIGITAL_X))
      chassis.pid_tuner_toggle();

    // Trigger the selected autonomous routine
    if (master.get_digital(DIGITAL_A) && master.get_digital(DIGITAL_UP)) {
      pros::motor_brake_mode_e_t preference = chassis.drive_brake_get();
      autonomous();
      chassis.drive_brake_set(preference);
    }

    // Allow PID Tuner to iterate
    chassis.pid_tuner_iterate();
  }

  // Disable PID Tuner when connected to a comp switch
  else {
    if (chassis.pid_tuner_enabled())
      chassis.pid_tuner_disable();
  }
}

/**
 * Runs the operator control code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the operator
 * control mode.
 *
 * If no competition control is connected, this function will run immediately
 * following initialize().
 *
 * If the robot is disabled or communications is lost, the
 * operator control task will be stopped. Re-enabling the robot will restart the
 * task, not resume it from where it left off.
 */
void opcontrol() {
  // This is preference to what you like to drive on
  chassis.drive_brake_set(MOTOR_BRAKE_BRAKE);
  int claw_open_timer = 0; // counts down while the claw opens after pressing right arrow

  //check button states first to prevent conflicts



  /*L1 does top stage and mid
  l2 same as l1 but activates pnematic
  r2 opens the claw intake, r1 closes it, let go to stop
  y spins the toggle forward, b spins it backward, let go to stop
  right arrow is the toggle blocker (pneumatic B) and spins the claw, down arrow is the cleaver (pneumatic A)
  l1 lifts up, l2 lifts down, let go to brake where it is
  */
  while (true) {
    // Gives you some extras to make EZ-Template ezier
    ez_template_extras();

    chassis.opcontrol_tank();  // Tank control
    //chassis.opcontrol_arcade_standard(ez::SPLIT);   // Standard split arcade
    //chassis.opcontrol_arcade_standard(ez::SINGLE);  // Standard single arcade
    //chassis.opcontrol_arcade_flipped(ez::SPLIT);    // Flipped split arcade
    // chassis.opcontrol_arcade_flipped(ez::SINGLE);   // Flipped single arcade

    // . . .
    // Put more user control code here!
    // . . 
    
  bool r1_pressed=master.get_digital(DIGITAL_R1);
  bool r2_pressed=master.get_digital(DIGITAL_R2);
  bool l1_pressed=master.get_digital(DIGITAL_L1);
  bool l2_pressed=master.get_digital(DIGITAL_L2);
  bool y_pressed=master.get_digital(DIGITAL_Y);
  bool b_pressed=master.get_digital(DIGITAL_B);

// Claw intake motor control - hold R2 to open, hold R1 to close, let go to stop
if(r2_pressed){
  setClawIntake(127);    // Open claw
}
else if(r1_pressed){
  setClawIntake(-127);   // Close claw
}
else if(claw_open_timer > 0){
  setClawIntake(-127);   // Spin claw (R1 direction) after pressing right arrow
  claw_open_timer--;
}
else {
  setClawIntake(0);      // Stop and hold in place (brake is set to hold)
}

// Lift motor control - L1 goes up, L2 goes down, let go to brake where it is
if(l1_pressed){
  setLift(-127);  // Lift up
}
else if(l2_pressed){
  setLift(127);   // Lift down
}
else {
  setLift(0);     // Stop and hold in place (brake is set to hold)
}

// Toggle motor control - hold Y to spin forward, hold B to spin backward, let go to stop
if(y_pressed){
  setToggle(127);   // Spin forward
}
else if(b_pressed){
  setToggle(-127);  // Spin backward
}
else {
  setToggle(0);     // Stop
}

/*    //R1/R2: control claw motor (full power)
if(r1_pressed && !r2_pressed && !l1_pressed && !l2_pressed){ 
  setClawIntake(-127); //Intakes balls 

}
else if(r2_pressed && !l1_pressed && !l2_pressed){ //outtake balls out of bottom
  setClawIntake(127);//full reverse
  setLift(-127);
}
//stop
else if(l1_pressed){
  setClawIntake(-127);
  setLift(127);
}
else if(l2_pressed){
  setLift(127);
  setClawIntake(-127);
  setMidGoal(true);
}
else{
  setClawIntake(0);
  setLift(0);
  setMidGoal(false);
}
*/

//pneumatics
if(master.get_digital_new_press(DIGITAL_RIGHT)){ //only going to use one button press until you let go NEED
  toggleToggleBlocker(); // toggle blocker
  claw_open_timer = 25;  // and spin the claw, 25 loops x 10ms = 0.25 seconds
}

if(master.get_digital_new_press(DIGITAL_DOWN)){ //only one press until you let go
  toggleCleaver(); // cleaver
}





    pros::delay(ez::util::DELAY_TIME);  // This is used for timer calculations!  Keep this ez::util::DELAY_TIME
  }
}

