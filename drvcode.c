// --- Pin Definitions ---
const int x_step = 2;
const int y_step = 3;
const int z_step = 4;
const int x_dir = 5;
const int y_dir = 6;
const int z_dir = 7;
const int sys_en = 8;

// --- Software Limits (Hardcoded Ranges) ---
// Adjust these max steps based on your actual axis lengths
const long X_MAX_STEPS = 10000;
const long Y_MAX_STEPS = 10000;
const long Z_MAX_STEPS = 10000;
const long MIN_STEPS = 0;

// --- Position Tracking ---
long currentX = 0;
long currentY = 0;
long currentZ = 0;

// --- Speed Control ---
// Microseconds between step pulses (lower = faster)
int stepDelay = 1000;

void setup() {
  // Initialize all pins
  pinMode(x_step, OUTPUT);
  pinMode(x_dir, OUTPUT);
  pinMode(y_step, OUTPUT);
  pinMode(y_dir, OUTPUT);
  pinMode(z_step, OUTPUT);
  pinMode(z_dir, OUTPUT);
  pinMode(sys_en, OUTPUT);

  // Enable motors by default (Active LOW is standard for A4988/DRV8825)
  enableMotors();

  Serial.begin(115200);
  Serial.println(
      "System Ready. Current Position is assumed to be X:0, Y:0, Z:0");
  Serial.println("Commands: A<x> <y> <z> (Absolute), R<x> <y> <z> (Relative), "
                 "H (Set Home), E (Enable), D (Disable)");
}

void loop() {
  // Listen for Serial commands from a UI or user
  if (Serial.available() > 0) {
    char cmd = Serial.read();

    switch (cmd) {
    case 'A': // Absolute Move: A 1000 500 200
    {
      long targetX = Serial.parseInt();
      long targetY = Serial.parseInt();
      long targetZ = Serial.parseInt();
      moveAbsolute(targetX, targetY, targetZ);
    } break;

    case 'R': // Relative Move: R 100 -50 20
    {
      long dX = Serial.parseInt();
      long dY = Serial.parseInt();
      long dZ = Serial.parseInt();
      moveRelative(dX, dY, dZ);
    } break;

    case 'H': // Set current position as Home (0,0,0)
      setCurrentAsHome();
      break;

    case 'E': // Enable Steppers
      enableMotors();
      break;

    case 'D': // Disable Steppers
      disableMotors();
      break;
    }
  }
}

// ==========================================
//        USEFUL CORE FUNCTIONS
// ==========================================

// 1. Move to an exact coordinate (Software limits applied here)
void moveAbsolute(long targetX, long targetY, long targetZ) {
  // Constrain targets so they cannot exceed your hardcoded physical limits
  targetX = constrain(targetX, MIN_STEPS, X_MAX_STEPS);
  targetY = constrain(targetY, MIN_STEPS, Y_MAX_STEPS);
  targetZ = constrain(targetZ, MIN_STEPS, Z_MAX_STEPS);

  Serial.print("Moving to -> X:");
  Serial.print(targetX);
  Serial.print(" Y:");
  Serial.print(targetY);
  Serial.print(" Z:");
  Serial.println(targetZ);

  // Move axes sequentially (Simple approach)
  // For simultaneous movement, you'd need Bresenham's line algorithm.
  stepAxis(x_step, x_dir, currentX, targetX);
  stepAxis(y_step, y_dir, currentY, targetY);
  stepAxis(z_step, z_dir, currentZ, targetZ);

  Serial.println("Movement Complete.");
}

// 2. Move relative to current position
void moveRelative(long deltaX, long deltaY, long deltaZ) {
  moveAbsolute(currentX + deltaX, currentY + deltaY, currentZ + deltaZ);
}

// 3. Low-level stepping function for a single axis
void stepAxis(int stepPin, int dirPin, long &currentPos, long targetPos) {
  if (currentPos == targetPos)
    return; // No movement needed

  // Set direction
  int dirState = (targetPos > currentPos) ? HIGH : LOW;
  digitalWrite(dirPin, dirState);

  // Step until target is reached
  while (currentPos != targetPos) {
    digitalWrite(stepPin, HIGH);
    delayMicroseconds(stepDelay);
    digitalWrite(stepPin, LOW);
    delayMicroseconds(stepDelay);

    // Update position tracker
    if (dirState == HIGH) {
      currentPos++;
    } else {
      currentPos--;
    }
  }
}

// 4. Set current physical location as 0,0,0
void setCurrentAsHome() {
  currentX = 0;
  currentY = 0;
  currentZ = 0;
  Serial.println("Current position set to Home (0,0,0).");
}

// 5. Motor Power Management
void enableMotors() {
  digitalWrite(sys_en, LOW); // Usually LOW enables drivers on standard shields
  Serial.println("Motors Enabled.");
}

void disableMotors() {
  digitalWrite(sys_en, HIGH);
  Serial.println("Motors Disabled (Free-spinning).");
}
