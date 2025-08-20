#include "DynamixelActuator.hpp"
#include "math.hpp"

#define TIMEOUT 10
#define ID_ADDR                 7
#define ID_ADDR_LEN             1

#define BAUDRATE_ADDR           8
#define BAUDRATE_ADDR_LEN       1

unsigned long DynamixelActuator::baudRate = 57600;
float DynamixelActuator::protocolVersion = 2.0;
bool DynamixelActuator::initialized = false;
DynamixelShield DynamixelActuator::shield;

void DynamixelActuator::Initialize() {
  initialized = true;

  shield.begin(baudRate);
  shield.setPortProtocolVersion(protocolVersion);
}

void DynamixelActuator::setReferenceAngle() {
  referenceAngle = getAngle();
}

void DynamixelActuator::setBaudRate(unsigned long baudRate) {
  DynamixelActuator::baudRate = baudRate;
}

void DynamixelActuator::setProtocolVersion(float protocolVersion) {
  DynamixelActuator::protocolVersion = protocolVersion;
}

bool DynamixelActuator::setId(uint8_t ID) {
  if (!initialized) {
    Initialize();
  }

  

  if (!shield.ping(ID)) {
    char buff[32];
    snprintf(buff, 255, "failed to ping: %u", ID);
    Serial.println(buff);

    return false;
  }

  this->ID = ID;
  return true;

}

bool DynamixelActuator::SetMode(OperatingMode mode) {
  shield.torqueOff(ID);
  bool success = shield.setOperatingMode(ID, mode);
  shield.torqueOn(ID);

  return success;
}

bool DynamixelActuator::setTorque(double torque) {

  return shield.setGoalCurrent(ID, torque, UNIT_PERCENT);
}

void DynamixelActuator::ListIds() {

  for(uint8_t id = 0; id < DXL_BROADCAST_ID; id++) 
      {
        if(shield.ping(id)) 
        {
        Serial.println(id);
        }
      }
}

bool DynamixelActuator::setAngle(double radians) {
  return shield.setGoalPosition(ID, radians*RAD_TO_DEG, UNIT_DEGREE);
}

double DynamixelActuator::getAngle() {
  return shield.getPresentPosition(ID, UNIT_DEGREE) * DEG_TO_RAD;
}