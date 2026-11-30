#include "PIDController.h"

PIDController:: PIDController(float kp, float ki, float kd)
{
    Kp=kp;
    Ki=ki;
    Kd=kd;

    error=0;
    previousError=0;
    integral=0;
    derivative=0;
    output=0;
    outputLimit=255;

    firstCall=true;
}


float PIDController:: compute(float currentError)
{
    error=currentError;
    unsigned long currentTime=millis();
    
    if(firstCall)
    {
        firstCall=false;
        previousTime=currentTime;
        previousError=error;
        return 0.0f;
        // just store value , return not meaningful output
    }
    float dt=(currentTime-previousTime)/1000.0f;//convert in sec
     // Safety: shouldn't happen, but guard anyway
    if (dt <= 0)
    {
        return output;
    }

    float P=Kp*error;

    integral+=error*dt;

    if(Ki!=0)
    {
        float intergralLimit=(outputLimit-20)/abs(Ki); // ok  if ki is 0.1,so this gives max integral 2550 and 0.1*2550 is 255;
        //20 is substracted for safety
        integral =constrain(integral, -intergralLimit, intergralLimit);
    }
    float I =Ki*integral;

    derivative=(error-previousError)/dt;
    float D=Kd*derivative;

    output=P+I+D;
    output=constrain(output, -outputLimit,outputLimit ); //capping


    previousError = error;
    previousTime = currentTime; // update the error and time

    return output;

}

//-----------------------------
// Reset PID variables
//-----------------------------
void PIDController::reset()
{
    error = 0;
    previousError = 0;
    integral = 0;
    derivative = 0;
    output = 0;

    previousTime = 0;
    firstCall = true;
}

// Set output limit
//-----------------------------
void PIDController::setOutputLimit(float limit)
{
    outputLimit = abs(limit);
}