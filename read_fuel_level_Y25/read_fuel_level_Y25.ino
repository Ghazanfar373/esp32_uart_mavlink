// Read fuel-level detect pins and print 0 or 1 on Serial.
// No MAVLink. Open the Serial Monitor at 115200 baud.
//
// Pin is INPUT_PULLUP:
//   0 = pin pulled low  = fuel level OK
//   1 = pin high        = fuel level low

#define Fuel_L1_Detect_Pin 4
#define Fuel_L2_Detect_Pin 18

unsigned long lastPrintMs = 0;

void setup()
{
  Serial.begin(115200);

  pinMode(Fuel_L1_Detect_Pin, INPUT_PULLUP);
  pinMode(Fuel_L2_Detect_Pin, INPUT_PULLUP);
}

void loop()
{
  if (millis() - lastPrintMs < 500) {
    return;
  }
  lastPrintMs = millis();

  int fuelLevel1 = digitalRead(Fuel_L1_Detect_Pin);
  int fuelLevel2 = digitalRead(Fuel_L2_Detect_Pin);

  Serial.print("L1:");
  Serial.print(fuelLevel1);
  Serial.print(" L2:");
  Serial.println(fuelLevel2);
}
