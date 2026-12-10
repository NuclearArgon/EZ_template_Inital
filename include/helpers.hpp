#include "main.h"

//Claw intake, Lift and Toggle
void setClawIntake(int clawIntakePower);
void setLift(int liftPower);
void setToggle(int togglePower);


//Pneumatics
void setCleaver(bool extended); //bool= Boolean= True or false
void setMidGoal(bool extended);
void toggleCleaver();
void toggleMidGoal();
void setToggleBlocker(bool extended);
void toggleToggleBlocker();