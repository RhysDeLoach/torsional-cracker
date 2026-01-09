///////////////////////////////////////////////////////////////////////////////
// File Name: torsionalCracker.ino
//
// Description: This program controls a torsional cracking mechanism by 
// monitoring a physical switch to trigger charge and fire relays while 
// commanding a stepper motor over RS-485 with defined motion parameters. It 
// manages state transitions to ensure proper sequencing and provides visual 
// feedback via onboard LEDs.
//
// Notes:
// Motor defaults to a resolution of x256 or 51200 microsteps/rev
// Max rotational velocty of 2^24 microsteps/sec
// Max rotational acceleration of 396727500 microsteps/sec^2
// Rotational acceleration (microsteps/sec^2) = L value * 6103.5
// Max L value = 65000
// Current rating = 1.05
// Driver current = Current rating * 1.4
//
// Record of Revisions (Date | Author | Change):  
// 08/18/2024 | Rhys DeLoach | Initial creation
///////////////////////////////////////////////////////////////////////////////

#include <ArduinoRS485.h>  // Include RS485 library for built-in support

int switchPin = A0; // Switch pin
int chargeRelayPin = D0; // Charge relay pin
int fireRelayPin = D1; // Fire relay pin
int chargeLED = LED_D0; // Charge LED
int fireLED = LED_D1; // Fire LED
int onLED = LEDG; //On LED

// Calculate preDelay and postDelay in microseconds for stable RS-485 transmission
constexpr auto bitduration{ 1.f / 9600 };
constexpr auto wordlen{ 9.6f };
constexpr auto preDelayBR{ bitduration * wordlen * 3.5f * 1e6 };
constexpr auto postDelayBR{ bitduration * wordlen * 3.5f * 1e6 };

float rotationDegrees = 180; // Desired degrees of rotation input
int stepCount = rotationDegrees / 360 * 51200; // Converts degrees input to microsteps
int rotationVelocity = 305175; // Velocity in microsteps/sec
float rotationAcceleration = 6103500; // Acceleration in microsteps/sec^2
int L_Value = rotationAcceleration / 6103.5; // Calculates the L value according to the desired acceleration
 
String message = "/1m72V" + String(rotationVelocity) + "L" + String(L_Value) + "P" + String(stepCount) + "R"; // Constructs the command string for the stepper motor
String currentSwitchState;
String previousSwitchState;

// Function to send RS485 commands
void sendRS485Command(String command) {
  delay(25); // Syncs the impact with the rotation
  RS485.beginTransmission();
  RS485.println(command + "\r");  // Send the command followed by a carriage return
  RS485.endTransmission();

  // Troubleshooting only
  // RS485.receive(); 
  // String receivedMessage = RS485.readString();
  // Serial.println("Message Received: ");
  // Serial.println(receivedMessage);
}

void setup() {
  pinMode(switchPin, INPUT); // Configure the switch pin as an input
  pinMode(chargeRelayPin, OUTPUT); // Configure the charge relay pin as an output
  pinMode(fireRelayPin, OUTPUT); // Configure the fire relay pin as an output
  pinMode(chargeLED, OUTPUT); // Configure the charge LED as an output
  pinMode(fireLED, OUTPUT); // Configure the fire LED as an output
  digitalWrite(onLED, OUTPUT); // Configure the on LED as an output
  digitalWrite(fireRelayPin, LOW); // Start fire relay off
  digitalWrite(chargeRelayPin, LOW); // Start charge relay off

  // Troubleshooting only
  // Serial.begin(9600);
  // while(!Serial);

  // Begin RS485 communication
  RS485.begin(9600);
  RS485.setDelays(preDelayBR, postDelayBR);

  RS485.noReceive(); // Disables receiving messages from motor

  currentSwitchState = "initialized";
  previousSwitchState = "initialized";

  Serial.println("RS485 communication started successfully.");
  digitalWrite(onLED, HIGH);
}

void loop() {
  // Check if switch is off and confirms previous switch state dependency
  if ((digitalRead(switchPin) == LOW) && (previousSwitchState != "Charged")) {
    digitalWrite(chargeRelayPin, HIGH); // Triggers Charge Relay
    digitalWrite(chargeLED, HIGH); // Triggers Charge LED
    delay(500);
    digitalWrite(chargeRelayPin, LOW); // Turn off Charge Relay
    digitalWrite(chargeLED, LOW); // Turn off Charge LED
    currentSwitchState = "Charged"; // Changes current state to charged
  } 

  // Check if the switch is on and confirms previous switch state dependency
  if ((digitalRead(switchPin) == HIGH) && (previousSwitchState != "Fired")) {
    digitalWrite(fireRelayPin, HIGH); // Triggers Fire Relay
    digitalWrite(fireLED, HIGH); // Triggers Fire LED
    sendRS485Command(message); // Send motor command
    delay(500);
    digitalWrite(fireRelayPin, LOW); // Turn off Fire Relay 
    digitalWrite(fireLED, LOW); // Turn off Fire LED
    currentSwitchState = "Fired"; // Changes current state to fired
  } 

  previousSwitchState = currentSwitchState;

  delay(250);

}