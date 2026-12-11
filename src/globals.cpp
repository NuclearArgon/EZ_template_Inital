#include "main.h"


//motors
pros::Motor clawintake_motor(-17,pros::v5::MotorGears::green); //Claw intake half motor (5.5W, 200 rpm) on port 17 - R2 open, R1 close
pros::MotorGroup lift_motors({18, -8}, pros::v5::MotorGears::blue); // Lift motors on ports 18 and 8 synced - L1/L2 control
pros::Motor toggle_motor(16,pros::v5::MotorGears::green); //Toggle half motor (5.5W, 200 rpm) on port 16 - Y forward, B backward

//Pneumatics
pros::adi::Pneumatics cleaver('A',false); // Cleaver on 3-wire port A - down arrow toggles it
pros::adi::Pneumatics mid_goal('C',false); // Match loader mechanism
pros::adi::Pneumatics toggle_blocker('B',false); // Toggle blocker on 3-wire port B - right arrow toggles it and spins the claw
/*Funtions to use for pneumatics
cleaver.extend();
cleaver.retract();
cleaver.toggle();
If I need to know if pistion s..is up or down do
cleaver.is_extend();
*/