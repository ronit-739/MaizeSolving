#include "JunctionDetector.h"

JunctionDetector :: JunctionDetector(SensorArray &s, MotorDriver &m): sensors(s),motors(m)
{
}


void JunctionDetector :: readPattern()
{
    sensors.readSensors();
    sensors.calibrateReadings();
    sensors.convertToBinary();
}

int JunctionDetector :: countActive(int start, int end)
{
    int *values=sensors.getBinaryValues();
    int count=0;

    for(int i=start; i<=end; i++)
    {
        if(values[i]==1)
        {
            count++;
        }
    }
    return count;
}

bool JunctionDetector::isNoLine()
{
    return countActive(0,7)==0;
}

bool JunctionDetector:: isAllLine()
{
    return countActive(0,7)>=0;
}

bool JunctionDetector :: possibleLeft()
{
    int leftCount=countActive(0,4);
    int rightCount=countActive(5,7);
    return (leftCount>=4 && rightCount<=1); // it is little bit inclined to left (5 sensors)

}
bool JunctionDetector :: possibleRight()
{
    int leftCount=countActive(3,7);
    int rightCount=countActive(0,2);
    return (leftCount<=1 && rightCount>=4); // it is little bit inclined to right (5 sensors)

}

void JunctionDetector :: inch()
{
    motors.forward(INCH_SPEED);
    delay(INCH_TIME);
    motors.stop();
    delay(100);
}

JunctionType JunctionDetector:: detectJunction()
{
    readPattern(); //first readingn of  the sensor

     // right only or right
    if(possibleRight())
    {
        inch(); // move an inch ahead
        readPattern();
        if(isNoLine())
        {
            return RIGHT_ONLY;
        }
        else
        {
            return STRAIGHT_RIGHT;
        }
    }


    // LEFT ONLY or STRAIGHT OR LEFT
    if (possibleLeft())
    {
        inch();

        // Second reading
        readPattern();

        if (isNoLine())
        {
            return LEFT_ONLY;
        }
        else
        {
            return STRAIGHT_LEFT;
        }
    }

    if(isAllLine())
    {
        inch();


        // second reading
        readPattern();
        if(isNoLine())
        {
            return T_JUNCTION;
        }
        else if(isAllLine)
        {
            return END_OF_MAZE;
        }
        else
        {
            return CROSS_JUNCTION;
        }
    }
    return NO_JUNCTION;
}

// Print result
void JunctionDetector::printJunction(JunctionType type)
{
    switch (type)
    {
        case LEFT_ONLY:
            Serial.println("Left Only");
            break;

        case RIGHT_ONLY:
            Serial.println("Right Only");
            break;

        case STRAIGHT_LEFT:
            Serial.println("Straight or Left");
            break;

        case STRAIGHT_RIGHT:
            Serial.println("Straight or Right");
            break;

        case T_JUNCTION:
            Serial.println("T Junction");
            break;

        case CROSS_JUNCTION:
            Serial.println("Cross Junction");
            break;

        case END_OF_MAZE:
            Serial.println("End of Maze");
            break;

        default:
            Serial.println("No Junction");
            break;
    }
}

