#include "main.h"


//motors
pros::Motor claw_motor(-17,pros::v5::MotorGears::green); //Claw half motor (5.5W, 200 rpm) on port 17 - R2 open, R1 close
pros::MotorGroup lift_motors({18, -8}, pros::v5::MotorGears::blue); // Lift motors on ports 18 and 8 synced - L1/L2 control

//Pneumatics
pros::adi::Pneumatics cleaver('B',false); // Cleaver on 3-wire port B - controller B toggles it
pros::adi::Pneumatics mid_goal('C',false); // Match loader mechanism
pros::adi::Pneumatics toggle_piston('A',false); // Toggle piston on 3-wire port A - controller A toggles it
/*Funtions to use for pneumatics
cleaver.extend();
cleaver.retract();
cleaver.toggle();
If I need to know if pistion s..is up or down do
cleaver.is_extend();
*/