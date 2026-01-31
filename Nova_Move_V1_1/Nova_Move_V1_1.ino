#include <AFMotor.h>  

AF_DCMotor rightMotor(1);  
AF_DCMotor leftMotor(2);   
AF_DCMotor fanMotor(3);  

#define TRIG_PIN A0  
#define ECHO_PIN A1  

#define LED_PIN 13   

byte command;
int motorSpeed = 120;  
int fanSpeed = 50;   
long duration;
int distance;
const int OBSTACLE_DISTANCE = 30;  
bool obstacleDetected = false;

bool ledState = false;
bool fanState = false;

void setup() {
  Serial.begin(9600);  
  

  pinMode(LED_PIN, OUTPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  

  digitalWrite(LED_PIN, LOW);
  digitalWrite(TRIG_PIN, LOW);
  

  rightMotor.setSpeed(motorSpeed);
  leftMotor.setSpeed(motorSpeed);
  fanMotor.setSpeed(fanSpeed);
  

  rightMotor.run(RELEASE);
  leftMotor.run(RELEASE);
  fanMotor.run(RELEASE);
  
  delay(2000);  
  
  Serial.println("\n======================================");
  Serial.println("   ENHANCED VOICE CONTROLLED ROBOT");
  Serial.println("   L293D Shield with AFMotor Library");
  Serial.println("======================================");
  Serial.println("Motor 1 (M1) = Right Wheel Motor");
  Serial.println("Motor 2 (M2) = Left Wheel Motor");
  Serial.println("Motor 3 (M3) = Fan Motor");
  Serial.println("Wheel Speed: " + String(motorSpeed) + "/255");
  Serial.println("Fan Speed: " + String(fanSpeed) + "/255");
  Serial.println("Ultrasonic: TRIG=A0, ECHO=A1");
  Serial.println("LED Pin: 13");
  Serial.println("Obstacle Distance: " + String(OBSTACLE_DISTANCE) + "cm");
  Serial.println("======================================");
  Serial.println("VC-02 Commands:");
  Serial.println("01 → Forward    | 02 → Backward");
  Serial.println("03 → Turn Left  | 04 → Turn Right");
  Serial.println("05 → Stop Motors");
  Serial.println("06 → Turn On LED");
  Serial.println("07 → Turn Off LED");
  Serial.println("08 → Turn On Fan");
  Serial.println("09 → Turn Off Fan");
  Serial.println("======================================");
  Serial.println("Say 'Hello Nova' to start!");
  Serial.println("======================================\n");
}

void loop() {
  checkObstacle();
  
  if (obstacleDetected) {
    stopMotors();
    Serial.println("[ULTRASONIC] Obstacle detected! Motors stopped.");
    
    delay(1000);
  }
  
  if (Serial.available()) {
    command = Serial.read();  
    
    Serial.print("VC-02 → 0x");
    if(command < 0x10) Serial.print("0");
    Serial.print(command, HEX);
    Serial.print(" → ");
    
    switch (command) {
      case 0x01:  // "move front"
        if (!obstacleDetected) {
          moveForward();
          Serial.println("FORWARD");
        } else {
          Serial.println("FORWARD (BLOCKED by obstacle)");
        }
        break;
        
      case 0x02:  // "move back"
        moveBackward();
        Serial.println("BACKWARD");
        break;
        
      case 0x03:  // "turn left"
        turnLeft();
        Serial.println("TURN LEFT");
        break;
        
      case 0x04:  // "turn right"
        turnRight();
        Serial.println("TURN RIGHT");
        break;
        
      case 0x05:  // "stop"
        stopMotors();
        Serial.println("MOTORS STOPPED");
        break;
        
      case 0x06:  // "light on" 
        turnOnLED();
        Serial.println("LED ON");
        break;
        
      case 0x07:  // "light off" 
        turnOffLED();
        Serial.println("LED OFF");
        break;
        
      case 0x08:  // "fan on" 
        turnOnFan();
        Serial.println("FAN ON");
        break;
        
      case 0x09:  // "fan off" 
        turnOffFan();
        Serial.println("FAN OFF");
        break;
        
      default:
        Serial.print("UNKNOWN COMMAND: 0x");
        Serial.println(command, HEX);
    }
  }
  
  static unsigned long lastCommandTime = 0;
  static bool motorsRunning = false;
  
  if(motorsRunning && (millis() - lastCommandTime > 3000)) {
    stopMotors();
    motorsRunning = false;
    Serial.println("[AUTO] Motors stopped (timeout)");
  }
}

void checkObstacle() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  
  duration = pulseIn(ECHO_PIN, HIGH);
  
  distance = duration * 0.034 / 2;
  
  if (distance > 0 && distance < OBSTACLE_DISTANCE) {
    if (!obstacleDetected) {
      obstacleDetected = true;
    }
  } else {
    obstacleDetected = false;
  }
  
}

void moveForward() {
  if (!obstacleDetected) {
    rightMotor.run(FORWARD);
    leftMotor.run(FORWARD);
    rightMotor.setSpeed(motorSpeed);
    leftMotor.setSpeed(motorSpeed);
  }
}

void moveBackward() {
  rightMotor.run(BACKWARD);
  leftMotor.run(BACKWARD);
  rightMotor.setSpeed(motorSpeed);
  leftMotor.setSpeed(motorSpeed);
}

void turnLeft() {
  rightMotor.run(FORWARD);
  leftMotor.run(BACKWARD);
  rightMotor.setSpeed(motorSpeed);
  leftMotor.setSpeed(motorSpeed);
}

void turnRight() {
  rightMotor.run(BACKWARD);
  leftMotor.run(FORWARD);
  rightMotor.setSpeed(motorSpeed);
  leftMotor.setSpeed(motorSpeed);
}

void stopMotors() {
  rightMotor.run(RELEASE);
  leftMotor.run(RELEASE);
}

void turnOnLED() {
  digitalWrite(LED_PIN, HIGH);
  ledState = true;
  Serial.println("[SYSTEM] LED turned ON");
}

void turnOffLED() {
  digitalWrite(LED_PIN, LOW);
  ledState = false;
  Serial.println("[SYSTEM] LED turned OFF");
}

void toggleLED() {
  ledState = !ledState;
  digitalWrite(LED_PIN, ledState ? HIGH : LOW);
  Serial.print("[SYSTEM] LED toggled ");
  Serial.println(ledState ? "ON" : "OFF");
}

void turnOnFan() {
  fanMotor.run(FORWARD);
  fanMotor.setSpeed(fanSpeed);
  fanState = true;
  Serial.println("[SYSTEM] Fan turned ON");
}

void turnOffFan() {
  fanMotor.run(RELEASE);
  fanState = false;
  Serial.println("[SYSTEM] Fan turned OFF");
}

void toggleFan() {
  if (fanState) {
    turnOffFan();
  } else {
    turnOnFan();
  }
}

void motorTest() {
  Serial.println("\n=== MOTOR TEST START ===");
  
  Serial.println("1. Forward (3 seconds)");
  moveForward();
  delay(3000);
  
  Serial.println("2. Backward (3 seconds)");
  moveBackward();
  delay(3000);
  
  Serial.println("3. Turn Left (2 seconds)");
  turnLeft();
  delay(2000);
  
  Serial.println("4. Turn Right (2 seconds)");
  turnRight();
  delay(2000);
  
  Serial.println("5. Stop");
  stopMotors();
  
  Serial.println("=== MOTOR TEST COMPLETE ===");
  Serial.println("Ready for voice commands...\n");
}

void printSystemStatus() {
  Serial.println("\n=== SYSTEM STATUS ===");
  Serial.print("LED: ");
  Serial.println(ledState ? "ON" : "OFF");
  Serial.print("Fan: ");
  Serial.println(fanState ? "ON" : "OFF");
  Serial.print("Obstacle Detected: ");
  Serial.println(obstacleDetected ? "YES" : "NO");
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");
  Serial.println("====================\n");
}