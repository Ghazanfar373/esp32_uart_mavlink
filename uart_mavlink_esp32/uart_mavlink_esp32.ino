// Test code for the mavlink interface stuff
// Basically stuff from https://discuss.ardupilot.org/t/mavlink-and-arduino-step-by-step/25566
//
// Connect to the serial port via Mission Planner (115200 baud) and it should connect and send parameters
// ESP-32U (ESP32-WROOM-32U) has no onboard LED.

#include <mavlink.h>
#define  Fuel_L1_Detect_Pin 4

// Hardware ports
COMMS_MAVLINK mavlink(Serial);
void send_param(void);
// Global variables
unsigned long _1Hz_timer = 0;
// --- Fuel level on pin 4: 0 = okay, 1 = under one liter ---
float param_fuel_level_1 = 0.0;


void setup()
{
  // Initialise the UART ports
  Serial.begin(115200);  // Open the mavlink port

  // Fuel Line Detect
  pinMode(Fuel_L1_Detect_Pin,INPUT_PULLUP);

  // Set up the mavlink connection
  mavlink.init();

}

void loop()
{
  // Handle any data we're being sent
  mavlink.update();

  // Send a heartbeat at 2 Hz
  if (millis() - _1Hz_timer > 500) {
    // Update timer
    _1Hz_timer = millis();
    // Send some data and a heartbeat
    char buf[50];
    if (digitalRead(Fuel_L1_Detect_Pin) == 0) {
      sprintf(buf, "Fuel Level is Okay");
      param_fuel_level_1 = 0;
    } else {
      sprintf(buf, "Fuel Level is under One Liter");
      param_fuel_level_1 = 1;
    }
    mavlink.send_heartbeat();
    mavlink.send_string(buf,sizeof(buf));

    send_param();
  }
}
// --- Send fuel level on pin 4 ---
void send_param(void) {

  mavlink_message_t msg;

  mavlink_msg_named_value_float_pack(mavlink.computer.system_id, mavlink.computer.component_id, &msg,
      millis(), "Fuel_Lvl_Low", param_fuel_level_1);

  mavlink.broadcast(msg);

  return;
}
