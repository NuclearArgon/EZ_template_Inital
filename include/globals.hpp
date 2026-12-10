#include "main.h"

//motors
extern pros::Motor clawintake_motor; //Claw intake half motor on port 17 R2 open, R1 close
extern pros::MotorGroup lift_motors; // Lift motors on ports 18 and 8 L1/L2
extern pros::Motor toggle_motor; //Toggle half motor on port 16 Y forward, B backward

//Pneumatics
extern pros::adi::Pneumatics cleaver; // Cleaver port B
extern pros::adi::Pneumatics mid_goal; //to stop the balls from coming out the middle
extern pros::adi::Pneumatics toggle_blocker; // Toggle blocker port A

