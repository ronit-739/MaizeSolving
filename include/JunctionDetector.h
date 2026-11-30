#ifndef JUNCTION_DETECTOR
#define JUNCTION_DETECTOR 

#include <Arduino.h>
#include "SensorArray.h"
#include "MotorDriver.h"

enum JunctionType     //its kind of creating your own dataType
{ 
    NO_JUNCTION,
    LEFT_ONLY,
    RIGHT_ONLY,
    STRAIGHT_LEFT,
    STRAIGHT_RIGHT,
    T_JUNCTION,
    CROSS_JUNCTION,
    END_OF_MAZE
};
class JunctionDetector
{
    private:
    SensorArray &sensors;
    MotorDriver &motors;

    const int INCH_SPEED= 100;
    const int INCH_TIME= 200;

   void readPattern(); // for reading raw data, normalize and convert to binanry all at once
   void inch(); // move an inch for junction verification

   int countActive(int start, int end); // help to find how many sensors are detecting in given set

   bool isNoLine(); // for checking cross, T while moving forward
   bool isAllLine();
   
   bool possibleLeft(); // just function that return is possible or not
   bool possibleRight(); // stops or move slow if true

   public:
   JunctionDetector(SensorArray &s, MotorDriver &m);
   JunctionType detectJunction();
   void printJunction(JunctionType type);
};
#endif