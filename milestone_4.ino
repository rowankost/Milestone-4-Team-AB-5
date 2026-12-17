/* TME 441
-  Milestone 4 - Putting it all together
-  
-  This program identifies and locates blocks in a bounded
-  area and moves them out of the area.  Once done, the
-  robot returns to its starting point.  
*
-  @code written Mac Jones, Muhammad Salehi, Rowan Kost, Kamran Shirbacheh
-  @version 2026
-  
-  Supporting code modules:
-  motor_control.h - controls motors through PID controller
-  sensors.ino - uses ultrasonic distance sensopr to return distance to object
-  driving.ino - executes linear travel and turning
-  object_manipulation.ino - controls lifting, grabbing, and rotation of the block
-  camera.ino - communicates with the HuskyLens for navigation data
-  navigation.ino - uses HuskyLens data to navigate to the blocks until close enough for object manipulation
*/
#include <Stepper.h>
#include <Servo.h>
#include <Encoder.h>
#include "motor_control.h"
#include "HUSKYLENS.h"

struct TagPose {
  int status;   // 1 if tag is found, 0 if not found, -1 if error
  int range;    // [cm] Range to tag
  int heading;  // [deg] Heading to tag relative to camera
};

HUSKYLENS cam;
// Initialize stepper motor with 2048 steps per revolution
// Replace In1, In2, In3, In4 with the pin numbers connected to the stepper motor driver
Stepper stm(2048, 35, 31, 33, 29);

// Initialize servo motor
Servo svm;

int find_nearest_edge();                                       // Call nearest edge
void returnToStart(float goal_x = 0.0f, float goal_y = 0.0f);  // Call return to start

int main() {
  init();

  // Initialize communication interfaces
  //Serial.begin(115200);  // USB serial for debugging
  Serial.begin(9600);
  Serial3.begin(9600);  // HuskyLens
  rangeToTarget();
  HUSKYLENSResult result;

  initMotors();

  // Configure HuskyLens camera
  while (!cam.begin(Serial3)) {
    Serial.println(F("Begin failed!"));
    Serial.println(F("1.Please recheck the \"Protocol Type\" in HUSKYLENS (General Settings>>Protocol Type>>Serial 9600)"));
    Serial.println(F("2.Please recheck the connection."));
    delay(100);
  }

  Serial.println("HuskyLens Connected!");
  cam.writeAlgorithm(ALGORITHM_TAG_RECOGNITION);
  delay(1000);

  // Set up Servo and stepper motors
  svm.attach(46, 500, 2500);
  stm.setSpeed(20);  // Set speed to 20 RPM
  for (int i = 0; i < 2; i++) {
    // Opens claw
    svm.write(90);
    // Serial.println("Claw Open");
    delay(1000);

    int tag_id;
    while (!cam.available()) {
      rotateCCW(1);
      if (cam.request()) {
        if (cam.available()) {
          tag_id = cam.read().ID;
          break;
        }
      }
    }
    Serial.print("Tag ID is: ");
    Serial.println(tag_id);

    pointToTag(tag_id);



    // Drives to block
    //if (rangeToTarget() > 3) {
    driveDistance(rangeToTarget() - 2);
    //Serial.println("Driving to Block");
    //}
    delay(500);
    grab_and_lift_block();
    find_nearest_edge();
    lower_and_flip_block_twice();
  }
  returnToStart();
}
