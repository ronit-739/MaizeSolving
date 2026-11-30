#include "SensorArray.h"
#include "MotorDriver.h"
#include "PIDController.h"
#include "JunctionDetector.h"

MotorDriver motors(
    27, 16, 17,
    14, 18, 19,
    23
);

SensorArray sensors;
PIDController pid(20.0, 0.0, 1.0);

JunctionDetector junctions(sensors, motors);

void setup()
{
    Serial.begin(9600);

    sensors.begin();

    Serial.println("Calibrating sensors...");
    sensors.calibrate();

    motors.begin();

    delay(1000);
}

void loop()
{
    // STEP 1: Check for a junction
    JunctionType junction = junctions.detectJunction();

    if (junction != NO_JUNCTION)
    {
        // STEP 2: Junction detected
        motors.stop();

        junctions.printJunction(junction);

        // Later: decide whether to turn left,
        // right, or go straight.

        return;
    }

    // STEP 3: No junction, so normal PID operation

    sensors.readSensors();
    sensors.calibrateReadings();
    sensors.convertToBinary();
    sensors.computeError();

    float error = sensors.getError();

    float correction = pid.compute(error);

    int baseSpeed = 120;

    int leftSpeed = baseSpeed + correction;
    int rightSpeed = baseSpeed - correction;

    motors.setMotor(leftSpeed, rightSpeed);
}