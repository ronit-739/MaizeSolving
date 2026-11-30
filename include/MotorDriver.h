#ifndef MOTOR_DRIVER_H
#define MOTOR_DRIVER_H

#include <Arduino.h>

class MotorDriver
{

 private:
  int PWMA;
  int AIN1;
  int AIN2;
 
  int PWMB;
  int BIN1;
  int BIN2;

  int STBY; //standby pin, it should be high to enable motor
  
  const int PWM_FREQUENCY=20000; //20KHz
  const int PWM_RESOLUTION =8 ; //  we can go upto 0-255


public:

MotorDriver(int pwma, int ain1, int ain2, int pwmb, int bin1, int bin2, int stby);
// this is a constructor

void begin(); // to initialize 

void setMotor(int leftSpeed, int rightSpeed); //sets the speed of both motor independently

void forward(int speed); // both motor forward
void backward(int speed);

void turnLeft(int speed);
void turnRight(int speed);

void stop();

};
#endif
