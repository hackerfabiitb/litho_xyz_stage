// --- Position Tracking ---
long currentX = 0;
long currentY = 0;
long currentZ = 0;

// The enable pin for your shield (often pin 8 for standard CNC shields)
const int sys_en = 8;

void setup() {
  pinMode(sys_en, OUTPUT);
  Serial.begin(115200);

  // Start with motors enabled (locked) for safety
  enableMotors();
}

void loop() {
  if (Serial.available() > 0) {
    char cmd = Serial.read();

    if (cmd == 'D') {
      // 1. DISABLE: Cuts power so the user can physically push the machine
      disableMotors();
    } else if (cmd == 'H') {
      // 2. SET HOME: The user pushed it to the corner, now we tell the code
      // this is 0
      setCurrentAsHome();
    } else if (cmd == 'E') {
      // 3. ENABLE: Locks the motors back in place to start working
      enableMotors();
    }
  }
}

// ==========================================
//        MANUAL HOMING FUNCTIONS
// ==========================================

void disableMotors() {
  // Setting the enable pin HIGH disables standard stepper drivers
  // (free-spinning)
  digitalWrite(sys_en, HIGH);
  Serial.println("Motors Disabled. You can now manually move the axes to the "
                 "starting point.");
}

void setCurrentAsHome() {
  // Resets our software trackers to 0
  currentX = 0;
  currentY = 0;
  currentZ = 0;
  Serial.println("Position saved! Current location is now X:0, Y:0, Z:0.");
}

void enableMotors() {
  // Setting the enable pin LOW turns the drivers on (motors lock)
  digitalWrite(sys_en, LOW);
  Serial.println(
      "Motors Enabled and locked. Ready to accept movement commands.");
}
