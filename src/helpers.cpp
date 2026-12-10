#include "main.h"


//claw intake, lift and toggle
void setClawIntake(int clawIntakePower){
    clawintake_motor.move(clawIntakePower);
}




//combined function incase whatever reason ig
void setLift(int liftPower){
    lift_motors.move(liftPower);
}

void setToggle(int togglePower){
    toggle_motor.move(togglePower);
}
/* setClawIntake(127); to turn it on
setClawIntake(0); to turn it off)*/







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

// toggle blocker
void setToggleBlocker(bool extended){
    if(extended){
        toggle_blocker.extend(); //true = open/extended
    }
    else{
        toggle_blocker.retract(); //false = closed/retracted
    }
}

void toggleToggleBlocker(){
     toggle_blocker.toggle();
    
}