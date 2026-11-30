#ifndef PID_CONTROLLER_H
#define PID_CONTROLLER_H

#include <Arduino.h>


class PIDController
{
    private:
    float Kp;
    float Ki; 
    float Kd;


    float error;
    float previousError;
    float integral;
    float derivative;
    float output;
    bool  firstCall;


    unsigned long previousTime;

    float outputLimit;

    public: 
    PIDController(float kp, float ki, float kd);

    float compute(float error); //takes error and calculalte neceassary desired speed;
    
    void reset(); //reset pid variables
    void setOutputLimit(float limit);
};


#endif