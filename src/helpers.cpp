#include "main.h"


//claw and lift
void setClaw(int clawPower){
    claw_motor.move(clawPower);
}




//combined function incase whatever reason ig
void setLift(int liftPower){
    lift_motors.move(liftPower);
}
/* setClaw(127); to turn it on
setClaw(0); to turn it off)*/







//pneumatics
//cleaver
void setCleaver(bool extended){
    if(extended){
        cleaver.extend(); //true = open/extended
    }
    else{
        cleaver.retract(); //false = closed/retracted
    }
}
void toggleCleaver(){
    cleaver.toggle();
}

//Mid goal pnematics
void setMidGoal(bool extended){
     if(extended){
        mid_goal.extend(); //true = open/extended
    }
    else{
        mid_goal.retract(); //false = closed/retracted
    }
}
void toggleMidGoal(){
    mid_goal.toggle();
}

// toggle piston
void setToggle(bool extended){
    if(extended){
        toggle_piston.extend(); //true = open/extended
    }
    else{
        toggle_piston.retract(); //false = closed/retracted
    }
}

void toggleToggle(){
     toggle_piston.toggle();
    
}