#include "SensorArray.h"
#include <Arduino.h>

void SensorArray :: begin()
{
    analogReadResolution(12); // esp32 12 bit resolution ADC

    for(int i=0; i<NUM_SENSORS; i++)
    {
       sensorMin[i]=4095;  // set the initial value for comparision
       sensorMax[i]=0;     // its like -inf and +inf
    }

}


//-------------
// read raw values
//-------------

void SensorArray::readSensors()
{
    for(int i=0; i<NUM_SENSORS;i++)
    {
        int total=0;
        for(int j=0; j<5; j++)
        {
            total+=analogRead(sensorPins[i]);
        }
        rawValues[i]=total/5;   // gets the average reading out of 5 reading for each sensor
    }
}


void SensorArray::calibrate()
{
  unsigned long startTime=millis();  // 32 bit long , millis give the current time
   
  while(millis()-startTime<5000)
  {
     readSensors();
    
     for(int i=0 ; i<NUM_SENSORS; i++)
     {
        if(rawValues[i]<sensorMin[i])
        {
            sensorMin[i]=rawValues[i];
        }
         if(rawValues[i]>sensorMax[i])
        {
            sensorMax[i]=rawValues[i];
        }
     }
     delay(10);

  }
}

//----------------
//Normalize the reading
//----------------

void SensorArray:: calibrateReadings()
{

 for(int i=0; i<NUM_SENSORS;i++)
{
    int range=sensorMax[i]-sensorMin[i];

    if(range>0)
    {
        calibratedValues[i]=(rawValues[i]-sensorMin[i])*1000/range;
        // this normalizes readin to 0 -1000 for each sensor
    }
    else
    {
        calibratedValues[i]=0;
    }

    calibratedValues[i]=constrain(calibratedValues[i], 0, 1000);
}

}

//--------------
//convert normalize reading to binary
//--------------


void SensorArray:: convertToBinary()
{
    for (int i = 0; i < NUM_SENSORS; i++)
    {
        if (calibratedValues[i] > threshold)
            binaryValues[i] = 1;

        else
            binaryValues[i] = 0;
    }
}

//--------------
//calculalte weighted error
//--------------

void SensorArray:: computeError()
{
    float weightedSum = 0;
    float activeCount=0;
  
   for(int i=0; i<NUM_SENSORS;i++)
   {
    float weight=(i-3.5)*2.0;
    if(binaryValues[i]==1)
    {
        weightedSum+=weight;
        activeCount++;
    }
   }
   if(activeCount>0)
   {
    errorValue=weightedSum/activeCount;
   }
}


void SensorArray::printSensorData()
{
    Serial.print("Raw: ");

    for (int i = 0; i < NUM_SENSORS; i++)
    {
        Serial.print(rawValues[i]);
        Serial.print("\t");
    }

    Serial.print("| Binary: ");

    for (int i = 0; i < NUM_SENSORS; i++)
    {
        Serial.print(binaryValues[i]);
    }

    Serial.print(" | Error: ");

    Serial.println(errorValue);
}



//---------
//getters (return value to desired locaion)
//---------


int * SensorArray:: getRawValues()
{
    return rawValues;
}
int *SensorArray:: getcalibratedValues()
{
    return calibratedValues;
}

int* SensorArray::getBinaryValues()
{
    return binaryValues;
}

float SensorArray::getError()
{
    return errorValue;
}

