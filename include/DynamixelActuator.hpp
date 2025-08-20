#include <DynamixelShield.h>


class DynamixelActuator {
public:
  DynamixelActuator() = default;
  bool SetMode(OperatingMode mode);
  bool setAngle(double radians);
  double getAngle();
  bool setTorque(double torque);
  void ListIds();
  bool setId(uint8_t ID);
  void setReferenceAngle();

  static void setBaudRate(unsigned long baudRate);
  static void setProtocolVersion(float protocolVersion);

  static DynamixelShield shield;
  static bool initialized;
  double referenceAngle = 0;
private:
  uint8_t ID = 0;

  
  static void Initialize();
  
  static unsigned long baudRate;
  static float protocolVersion;

  
};