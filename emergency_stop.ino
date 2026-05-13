/*
 * Industrial Emergency Stop System
 * Arduino-based with fail-safe relay logic.
 * System defaults to OFF (safe state) on power loss.
 * Requires manual reset after E-stop activation.
 */

#define ESTOP_PIN     2    // NC emergency stop button
#define RELAY_PIN     3    // Main power relay (NO - normally open)
#define RESET_PIN     4    // Manual reset button
#define STATUS_LED    13   // System status indicator

enum SystemState { SAFE, RUNNING, E_STOP };
SystemState state = SAFE;

unsigned long stopTime = 0;
const unsigned long cooldownPeriod = 5000; // 5s cooldown before reset allowed

void setup() {
  Serial.begin(9600);
  pinMode(ESTOP_PIN, INPUT_PULLUP);
  pinMode(RESET_PIN, INPUT_PULLUP);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(STATUS_LED, OUTPUT);
  
  // Start in safe state - relay OFF
  digitalWrite(RELAY_PIN, LOW);
  digitalWrite(STATUS_LED, LOW);
  
  Serial.println("=== Emergency Stop System ===");
  Serial.println("System in SAFE state. Press RESET to start.");
}

void loop() {
  bool estopPressed = (digitalRead(ESTOP_PIN) == HIGH); // NC opens = HIGH
  bool resetPressed = (digitalRead(RESET_PIN) == LOW);   // Active low
  
  switch (state) {
    case SAFE:
      digitalWrite(STATUS_LED, LOW);
      if (estopPressed) {
        state = E_STOP;
        stopTime = millis();
        Serial.println("E-STOP triggered (NC open)");
      } else if (resetPressed) {
        state = RUNNING;
        digitalWrite(RELAY_PIN, HIGH);
        Serial.println("System RUNNING - power on");
      }
      break;
      
    case RUNNING:
      digitalWrite(STATUS_LED, HIGH);
      if (estopPressed) {
        state = E_STOP;
        stopTime = millis();
        digitalWrite(RELAY_PIN, LOW);
        Serial.println("E-STOP! Power cut. Response: <100ms");
        Serial.println("Wait for cooldown, then press RESET.");
      }
      break;
      
    case E_STOP:
      digitalWrite(STATUS_LED, blink(stopTime));
      digitalWrite(RELAY_PIN, LOW);
      
      if (millis() - stopTime >= cooldownPeriod) {
        if (resetPressed && !estopPressed) {
          state = SAFE;
          Serial.println("E-Stop acknowledged. Returned to SAFE state.");
          Serial.println("Press RESET again to restart.");
        }
      }
      break;
  }
  
  delay(50);
}

bool blink(unsigned long ref) {
  return ((millis() - ref) / 250) % 2 == 0;
}
