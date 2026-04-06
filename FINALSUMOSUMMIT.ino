#include "Ultrasonic.h"

#define ULTRASONIC_PIN 4
#define TRIG_LEFT 2
#define ECHO_LEFT 3
#define TRIG_RIGHT 7
#define ECHO_RIGHT 8
#define IR_FRONT_LEFT  A0
#define IR_FRONT_RIGHT A1
#define IR_BACK        A2
#define M1A 10
#define M1B 9
#define M2A 6
#define M2B 5

#define WHITE_LINE_THRESHOLD 700
#define ENEMY_DISTANCE 80
#define PATROL_SPEED 100
#define BACK_FORWARD_SPEED 90
#define RECOVERY_DURATION 250
#define ATTACK_SPEED 220
#define TURN_SPEED 130

Ultrasonic ultrasonic(ULTRASONIC_PIN);
int irSensors[3];
int distances[3];
unsigned long patrolTimer = 0;
int patrolPhase = 0;
bool inAttackMode = false;  // Simple attack state

void setup() {
  Serial.begin(9600);
  
  pinMode(IR_FRONT_LEFT, INPUT);
  pinMode(IR_FRONT_RIGHT, INPUT);
  pinMode(IR_BACK, INPUT);
  pinMode(TRIG_LEFT, OUTPUT); pinMode(ECHO_LEFT, INPUT);
  pinMode(TRIG_RIGHT, OUTPUT); pinMode(ECHO_RIGHT, INPUT);
  pinMode(M1A, OUTPUT); pinMode(M1B, OUTPUT);
  pinMode(M2A, OUTPUT); pinMode(M2B, OUTPUT);
  
  stopMotors();
  Serial.println("=== PUSH ATTACK UNTIL WHITE/NO ENEMY ===");
  Serial.println("Attack→Push until white line OR enemy gone");
  Serial.println("5s STARTUP...");
  
  delay(5000);
  
  Serial.println("=== PATROL START ===");
  patrolPhase = 0;
  patrolTimer = millis();
  motorControl(PATROL_SPEED, PATROL_SPEED);
  delay(500);
  patrolPhase = 1;
  patrolTimer = millis();
}

void loop() {
  unsigned long now = millis();
  sampleSensors();
  
  Serial.print("IR:FL"); Serial.print(irSensors[0]); Serial.print(" FR"); Serial.print(irSensors[1]); 
  Serial.print(" B"); Serial.print(irSensors[2]); Serial.print(" F:"); Serial.print(distances[0]);
  Serial.print(" L:"); Serial.print(distances[1]); Serial.print(" R:"); Serial.print(distances[2]); 
  
  // 🔥 WHITE LINE = STOP ATTACK + TURN (HIGHEST PRIORITY)
  if (irSensors[0] > WHITE_LINE_THRESHOLD || irSensors[1] > WHITE_LINE_THRESHOLD) {
    Serial.println(" → FRONT WHITE → ABANDON ATTACK → TURN!");
    motorControl(-TURN_SPEED, TURN_SPEED);
    delay(RECOVERY_DURATION * 2);
    inAttackMode = false;  // STOP ATTACK
    return;
  }
  if (irSensors[2] > WHITE_LINE_THRESHOLD) {
    Serial.println(" → BACK WHITE → FWD!");
    motorControl(BACK_FORWARD_SPEED, BACK_FORWARD_SPEED);
    delay(RECOVERY_DURATION);
    inAttackMode = false;  // STOP ATTACK
    return;
  }
  
  // 🔥 ATTACK MODE: PUSH FORWARD until WHITE or NO ENEMY
  if (distances[0] < ENEMY_DISTANCE && distances[0] > 0) {
    inAttackMode = true;
    Serial.println(" → PUSH ATTACK 220! (until white/no enemy)");
    motorControl(ATTACK_SPEED, ATTACK_SPEED);  // FULL FORWARD PUSH
  } 
  // NO ENEMY → END ATTACK
  else if (inAttackMode) {
    Serial.println(" → NO ENEMY → END ATTACK");
    inAttackMode = false;
  }
  
  // OTHER MODES only if NOT ATTACKING
  if (!inAttackMode) {
    if (distances[1] < ENEMY_DISTANCE && distances[1] > 0) {
      Serial.println(" → LEFT → PIVOT L!");
      motorControl(-TURN_SPEED, TURN_SPEED);
    }
    else if (distances[2] < ENEMY_DISTANCE && distances[2] > 0) {
      Serial.println(" → RIGHT → PIVOT R!");
      motorControl(TURN_SPEED, -TURN_SPEED);
    }
    else {
      caterpillarPatrol(now);
    }
  }
  
  delay(30);
}

void sampleSensors() {
  irSensors[0] = analogRead(IR_FRONT_LEFT);
  irSensors[1] = analogRead(IR_FRONT_RIGHT);
  irSensors[2] = analogRead(IR_BACK);
  
  distances[0] = ultrasonic.MeasureInCentimeters();
  distances[0] = (distances[0] > 0) ? distances[0] : 999;
  distances[1] = getHCSR04Distance(TRIG_LEFT, ECHO_LEFT);
  distances[2] = getHCSR04Distance(TRIG_RIGHT, ECHO_RIGHT);
}

int getHCSR04Distance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW); delayMicroseconds(2);
  digitalWrite(trigPin, HIGH); delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH, 30000);
  int dist = duration * 0.034 / 2;
  return (dist > 0 && dist < 400) ? dist : 999;
}

void caterpillarPatrol(unsigned long now) {
  unsigned long elapsed = now - patrolTimer;
  
  if (elapsed >= 500) {
    patrolPhase = (patrolPhase + 1) % 3;
    patrolTimer = now;
    
    Serial.print("PATROL ");
    switch(patrolPhase) {
      case 0: Serial.println("SHORT-FWD"); motorControl(PATROL_SPEED, PATROL_SPEED); break;
      case 1: Serial.println("CAT-BACK"); motorControl(PATROL_SPEED, -PATROL_SPEED); break;
      case 2: Serial.println("SHORT-FWD"); motorControl(PATROL_SPEED, PATROL_SPEED); break;
    }
  }
}

void motorControl(int leftSpeed, int rightSpeed) {
  if (leftSpeed >= 0) {
    digitalWrite(M2A, LOW); analogWrite(M2B, leftSpeed);
  } else {
    digitalWrite(M2B, LOW); analogWrite(M2A, -leftSpeed);
  }
  if (rightSpeed >= 0) {
    digitalWrite(M1B, LOW); analogWrite(M1A, rightSpeed);
  } else {
    digitalWrite(M1A, LOW); analogWrite(M1B, -rightSpeed);
  }
}

void stopMotors() {
  digitalWrite(M1A, LOW); digitalWrite(M1B, LOW);
  digitalWrite(M2A, LOW); digitalWrite(M2B, LOW);
}