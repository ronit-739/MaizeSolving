#include "MotorDriver.h"

MotorDriver:: MotorDriver(int pwma, int ain1, int ain2, int pwmb, int bin1, int bin2, int stby)
{
  PWMA=pwma;
  AIN1=ain1;
  AIN2=ain2;
  PWMB=pwmb;
  BIN1=bin1;
  BIN2=bin2;
  STBY=stby;
}


void MotorDriver:: begin()
{
pinMode(AIN1, OUTPUT);
pinMode(AIN2, OUTPUT);
pinMode(BIN1, OUTPUT);
pinMode(BIN2, OUTPUT);

pinMode(STBY, OUTPUT);

ledcAttach(PWMA, PWM_FREQUENCY, PWM_RESOLUTION);
ledcAttach(PWMB, PWM_FREQUENCY, PWM_RESOLUTION);

digitalWrite(STBY, HIGH);

stop();//
}

void MotorDriver :: setMotor(int leftSpeed, int rightSpeed)
{
    leftSpeed=constrain(leftSpeed, -255, 255);
    rightSpeed=constrain(rightSpeed, -255, 255);
    //this limits the speed

    //now we control the direction of left motor
    if(leftSpeed>0)
    {
        digitalWrite(AIN1, HIGH);
        digitalWrite(AIN2, LOW);

    }
    else
    {
        digitalWrite(AIN1, LOW);
        digitalWrite(AIN2, HIGH);
    }
    ledcWrite(PWMA, abs(leftSpeed));

    // for right motor direction
    
    if(rightSpeed>0)
    {
        digitalWrite(BIN1, HIGH);
        digitalWrite(BIN2, LOW);

    }
    else
    {
        digitalWrite(BIN1, LOW);
        digitalWrite(BIN2, HIGH);
    }
    ledcWrite(PWMB, abs(rightSpeed));
    


}

void MotorDriver :: forward(int speed)
{
    setMotor(speed, speed);
}

void MotorDriver :: backward(int speed)
{
    setMotor(-speed, -speed);
}

void MotorDriver :: turnLeft(int speed)
{
    setMotor(-speed, speed);
}

void MotorDriver :: turnRight(int speed)
{
    setMotor(speed, -speed);
}

void MotorDriver::stop()
{
 ledcWrite(PWMA,0);
 ledcWrite(PWMB,0);

digitalWrite(AIN1, LOW);
digitalWrite(AIN2, LOW);

digitalWrite(BIN1, LOW);
digitalWrite(BIN2, LOW);

}




