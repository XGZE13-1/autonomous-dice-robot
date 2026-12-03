#include <Servo.h>
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

// 5 servos
Servo leg1;
Servo leg2;
Servo leg3;
Servo leg4;
Servo leg5;

// MPU6050
Adafruit_MPU6050 mpu;

// Servo angles
int retractAngle = 115;   // Retracted
int kickAngle = 25;       // Fully extended

// Stability detection
float gyroThreshold = 0.25;
float accelMin = 8.0;
float accelMax = 11.5;

int stableNeed = 8;
int stableCount = 0;

void setup() {

  Serial.begin(9600);

  // Servo signal pins
  leg1.attach(8);
  leg2.attach(6);
  leg3.attach(5);
  leg4.attach(10);
  leg5.attach(3);

  // Start with all legs retracted
  retractAll();

  // Start MPU6050
  if (!mpu.begin()) {
    Serial.println("MPU6050 not found!");

    while (1) {
      delay(10);
    }
  }

  Serial.println("MPU6050 ready!");

  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
}

void loop() {

  // Check if dice is stable
  if (isStable()) {
    stableCount++;
  }
  else {
    stableCount = 0;

    // If dice is moving, keep all legs retracted
    retractAll();

    Serial.println("Not stable. Do nothing.");
  }

  // Only act after the dice has been stable enough
  if (stableCount >= stableNeed) {

    int face = detectFace();

    Serial.print("Stable. Face up: ");
    Serial.println(face);

    // If face 6 is already up
    if (face == 6) {

      retractAll();

      Serial.println("Target reached. Stop.");
    }

    // If face 1-5 is up
    else if (face >= 1 && face <= 5) {

      kickFace(face);

      // The dice will now move,
      // so start stability detection again
      stableCount = 0;
    }

    else {

      Serial.println("Face unclear.");

      retractAll();
    }
  }

  delay(100);
}

// STABILITY CHECK

bool isStable() {

  sensors_event_t accel, gyro, temp;

  mpu.getEvent(&accel, &gyro, &temp);

  float ax = accel.acceleration.x;
  float ay = accel.acceleration.y;
  float az = accel.acceleration.z;

  float gx = gyro.gyro.x;
  float gy = gyro.gyro.y;
  float gz = gyro.gyro.z;

  // Total rotational speed
  float gyroTotal =
    abs(gx) +
    abs(gy) +
    abs(gz);

  // Total acceleration
  float accelTotal =
    sqrt(ax * ax + ay * ay + az * az);

  Serial.print("gyroTotal: ");
  Serial.print(gyroTotal);

  Serial.print(" accelTotal: ");
  Serial.println(accelTotal);

  // Very little rotation
  bool gyroStable =
    gyroTotal < gyroThreshold;

  // Acceleration approximately equal to gravity
  bool accelStable =
    accelTotal > accelMin &&
    accelTotal < accelMax;

  return gyroStable && accelStable;
}

// FACE DETECTION

int detectFace() {

  sensors_event_t accel, gyro, temp;

  mpu.getEvent(&accel, &gyro, &temp);

  float ax = accel.acceleration.x;
  float ay = accel.acceleration.y;
  float az = accel.acceleration.z;

  float absX = abs(ax);
  float absY = abs(ay);
  float absZ = abs(az);

  // X axis
  if (absX > absY && absX > absZ) {

    if (ax > 0) {
      return 2;
    }
    else {
      return 5;
    }
  }

  // Y axis
  if (absY > absX && absY > absZ) {

    if (ay > 0) {
      return 4;
    }
    else {
      return 3;
    }
  }

  // Z axis
  if (absZ > absX && absZ > absY) {

    if (az > 0) {
      return 6;
    }
    else {
      return 1;
    }
  }

  return 0;
}

void kickFace(int face) {

  // Make absolutely sure every leg starts retracted
  retractAll();

  Serial.print("Kicking face: ");
  Serial.println(face);

  // Slowly extend the selected leg 

  if (face == 1) {

    for (int angle = retractAngle;
         angle >= kickAngle;
         angle--) {

      leg1.write(angle);
      delay(15);
    }
  }

  else if (face == 2) {

    for (int angle = retractAngle;
         angle >= kickAngle;
         angle--) {

      leg2.write(angle);
      delay(15);
    }
  }

  else if (face == 3) {

    for (int angle = retractAngle;
         angle >= kickAngle;
         angle--) {

      leg3.write(angle);
      delay(15);
    }
  }

  else if (face == 4) {

    for (int angle = retractAngle;
         angle >= kickAngle;
         angle--) {

      leg4.write(angle);
      delay(15);
    }
  }

  else if (face == 5) {

    for (int angle = retractAngle;
         angle >= kickAngle;
         angle--) {

      leg5.write(angle);
      delay(15);
    }
  }

  delay(1000);

  // Slowly retract

  if (face == 1) {

    for (int angle = kickAngle;
         angle <= retractAngle;
         angle++) {

      leg1.write(angle);
      delay(15);
    }
  }

  else if (face == 2) {

    for (int angle = kickAngle;
         angle <= retractAngle;
         angle++) {

      leg2.write(angle);
      delay(15);
    }
  }

  else if (face == 3) {

    for (int angle = kickAngle;
         angle <= retractAngle;
         angle++) {

      leg3.write(angle);
      delay(15);
    }
  }

  else if (face == 4) {

    for (int angle = kickAngle;
         angle <= retractAngle;
         angle++) {

      leg4.write(angle);
      delay(15);
    }
  }

  else if (face == 5) {

    for (int angle = kickAngle;
         angle <= retractAngle;
         angle++) {

      leg5.write(angle);
      delay(15);
    }
  }

  Serial.println("Kick complete.");
}

void retractAll() {

  leg1.write(retractAngle);
  leg2.write(retractAngle);
  leg3.write(retractAngle);
  leg4.write(retractAngle);
  leg5.write(retractAngle);
}