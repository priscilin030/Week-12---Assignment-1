/*
  DN1010 Experimental Interaction, Priscilla Lin 2026
  Week 12 - Physical / Remote Computing
  ESP32-C3 Sensor Servo Example
  When distance is less than 20cm, ultrasonic sensor triggers servo to turn 180º.
  Additional Components: Servo Motor, HC-SR04 Sensor
*/

// ====== Reference Libraries ======
#include <ESP32Servo.h>

// ====== Set Servo ======
#define SERVO_PIN 7

// ====== Set HC-SR04 Sensor ======
#define TRIG_PIN  3
#define ECHO_PIN  4
#define DISTANCE_THRESHOLD  20 // changed the sensor trigger distance to 20cm

// ====== Create Servo Objects ======
Servo servo;

// ====== Sensor Variables ======
float duration_us, distance_cm;

void setup() {
  // ====== Setup Serial Monitor ======
  Serial.begin(115200);

  // ====== Setup Sensor / Servo ======
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(8, OUTPUT);


  ESP32PWM::allocateTimer(0);
	ESP32PWM::allocateTimer(1);
	ESP32PWM::allocateTimer(2);
	ESP32PWM::allocateTimer(3);
	servo.setPeriodHertz(50);
	servo.attach(SERVO_PIN, 500, 2000);
  servo.write(0);
}

void loop() {
  // ====== Sensor / Servo Output ======
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  duration_us = pulseIn(ECHO_PIN, HIGH);
  distance_cm = 0.017 * duration_us;
  if (distance_cm < DISTANCE_THRESHOLD) {
    servo.write(50); // changed the rotation to 50 degrees
     digitalWrite(8, LOW); // turn the LED on

  } else {
    servo.write(0); // kept the rotation to 0
     digitalWrite(8, HIGH); // turn the LED off
  } 
  // ====== Serial Output ======
  Serial.print("Distance: ");
  Serial.print(distance_cm);
  Serial.println(" cm");

  delay(500);
}

// Learnt how to connect a sensor to a servo
// This will be a useful skill to use when working with sensor to activate motors