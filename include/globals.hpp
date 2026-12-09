#include "main.h"

//motors
extern pros::Motor claw_motor; //Claw half motor on port 17 R1 open, R2 close
extern pros::MotorGroup lift_motors; // Lift motors on ports 18 and 8 L1/L2

//Pneumatics
extern pros::adi::Pneumatics cleaver; // Cleaver port B
extern pros::adi::Pneumatics mid_goal; //to stop the balls from coming out the middle
extern pros::adi::Pneumatics toggle_piston; // Toggle piston port A

