#ifndef SENSOR_ARRAY_H
#define SENSOR_ARRAY_H


#include <Arduino.h>


#define NUM_SENSORS 8


class SensorArray{

private:

 const uint8_t sensorPins[NUM_SENSORS]=
 {
    32,33,34,35,36,39,25,26
 };  //defining the pins in microcontroller


 int rawValues[NUM_SENSORS];
 int calibratedValues[NUM_SENSORS];
 int sensorMin[NUM_SENSORS];
 int sensorMax[NUM_SENSORS];
 int binaryValues[NUM_SENSORS];


 int threshold=500; //for white and black seperation
 int errorValue=0;


public:

   void begin();    // to set the initial value (prerequisite)
   void readSensors();   // just read the average reading
   void calibrate();     // for taking the reading and finding max,min
   void calibrateReadings(); //normalizes the reading
   int * getRawValues();   // gives the first address of array containing the raw values
   int *getcalibratedValues(); //gives calibrated values


   // later added
    void convertToBinary(); //convert like 00011000
    void computeError(); 
    float  getError();     //to get deviation from 0;
    int* getBinaryValues();
    void printSensorData();


};

#endif



