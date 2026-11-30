#include "SensorArray.h"
#include "MotorDriver.h"
#include "PIDController.h"


MotorDriver motors(
    27, 16, 17,  // Left motor
    14, 18, 19,  // Right motor
    23           // STBY
);


SensorArray sensors;  // object creation
PIDController pid(20.0, 0.0, 1.0);
void setup()
{
    Serial.begin(9600);
    sensors.begin();
    Serial.println("Calibraring sensors...");
    sensors.calibrate(); // for 5 sec black and white background
    Serial.println("Calibrarion Complete.");


    motors.begin(); // setup for motors
    delay(1000);

}



void loop()
{
/*
// Check for junction
    JunctionType result = junctions.detectJunction();

    if (result != NO_JUNCTION)
    {
        motors.stop();

        junctions.printJunction(result);

        // Temporary: stop at the first detected junction.
        // Later we will add turning and maze-solving logic.
        while (true)
        {
            motors.stop();
            delay(100);
        }
    }
        */


    sensors.readSensors();
    sensors.calibrateReadings(); //normalize

    /* printing
    int *values=sensor.getcalibratedValues();
    for(int i=0; i<NUM_SENSORS; i++)
    {
        Serial.print(values[i]);
        Serial.print("\t");
    }
    Serial.println();
    delay(50);
    */
   sensors.convertToBinary();
   sensors.computeError();
   sensors.printSensorData();
   delay(50);

   float error=sensors.getError();
   float correction=pid.compute(error);


   int baseSpeed=120; // base motor speed;
   int leftSpeed=baseSpeed+correction;
   int rightSpeed=baseSpeed-correction;

    motors.setMotor(leftSpeed, rightSpeed);

    // Debugging
    Serial.print("Error: ");
    Serial.print(error);

    Serial.print(" | Correction: ");
    Serial.print(correction);

    Serial.print(" | Left: ");
    Serial.print(leftSpeed);

    Serial.print(" | Right: ");
    Serial.println(rightSpeed);

    delay(50);


}