#include <DynamixelShield.h>

#include "DynamixelActuator.hpp"
#include "Vector2.hpp"

#include "math.hpp"
#include "FABRIK.hpp"
#include <algorithm>

const double MOTOR_1_TEETH = 42;
const double MOTOR_2_TEETH = 32;
const double JOINT_TEETH = 60;

const double MOTOR_1_TO_JOINT = MOTOR_1_TEETH / JOINT_TEETH;
const double MOTOR_2_TO_JOINT = MOTOR_2_TEETH / JOINT_TEETH;

DynamixelActuator motor1;
DynamixelActuator motor2;

IKParams params;

void setup()
{

  Serial.begin(115200);
  while (!Serial)
    ;

  motor1.setId(1);
  motor2.setId(2);

  motor1.SetMode(OP_CURRENT_BASED_POSITION);
  motor2.SetMode(OP_CURRENT_BASED_POSITION);

  motor1.setTorque(0);
  motor2.setTorque(0);

  params.base = Vector2<double>(0, 0);
  params.link1Length = 233; //mm
  params.link2Length = 286; //mm
  params.target = Vector2<double>(1000, -1000);
  params.maxIterations = 25;
  params.joint1MinAngle = -M_PI_2;
  params.joint1MaxAngle = M_PI_2;
  params.joint2MinAngle = -M_PI_2;
  params.joint2MaxAngle = M_PI_2;

  

  motor1.setReferenceAngle();
  motor2.setReferenceAngle();

}



void loop()
{
    if (Serial.available() > 0) {
    

    params.target.setX(Serial.parseFloat());
    params.target.setY(Serial.parseFloat());

    while (Serial.available() > 0) {
      Serial.read(); 
    }


    IKResult result = solveFABRIK(params);


    double motor1Angle = motor1.referenceAngle;
    double desiredMotor1Angle = motor1Angle + (result.joint1) / MOTOR_1_TO_JOINT;
    motor1.setAngle(desiredMotor1Angle);

    double motor2Angle = motor2.referenceAngle;
    double desiredMotor2Angle = motor2Angle + (result.joint2) / MOTOR_2_TO_JOINT;
    motor2.setAngle(desiredMotor2Angle);


    motor1.setTorque(5);
    motor2.setTorque(2);
    


  }

}