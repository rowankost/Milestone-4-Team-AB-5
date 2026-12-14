/* TME 441
*  Milestone 3 - Object manipulation
*
*  This template includes example code to test your stepper and servo motors.
*  Once you are done testing, you should create your own Arduino sketch and
*  import the rest of your reusable code (motor_control.h and other *.ino files).
*
*  @author Matthew Ford
*  @version 2026
*/
#include <Stepper.h>
#include <Servo.h>
#include "motor_control.h"
int Maxspeed = 1500;

// Global variables for the stepper motor homing function (see below)
volatile bool swPressed = false;  // Flag to indicate if the limit switch is pressed

// Initialize stepper motor with 2048 steps per revolution
// Replace In1, In2, In3, In4 with the pin numbers connected to the stepper motor driver
Stepper stm(2048, 35, 31, 33, 29);

// Initialize servo motor
Servo svm;

// Establish variables
int range;

int main() {
  init();

  // Initialize communication interfaces
  Serial.begin(115200);  // USB serial for debugging
  //Serial.begin(9600);


  // while(true){
  //   range = rangeToTarget();
  //   Serial.print("Range to target: ");
  //   Serial.print(range);
  //   Serial.println(" cm");
  //   delay(1000);
  // }
  range = rangeToTarget();

  /* Initialize the servo motor
  Replace PIN with the pin number connected to the servo motor control signal.
  The second and third parameters specify the minimum and maximum pulse widths
  corresponding to 0 and 180 degrees. If your servo motor does not turn far
  enough, try adjusting these values.
  */
  svm.attach(46, 500, 2500);
  stm.setSpeed(20);  // Set speed to 20 RPM

  // Opens claw
  svm.write(90);
  Serial.println("Claw Open");
  delay(1000);

  // Drives to block
  if (range > 3) {
    driveDistance(range - 3);
    Serial.println("Driving to Block");
  }
  delay(500);

  // Closes claw on block
  svm.write(0);
  Serial.println("Claw Closed");
  delay(500);

  // Lifts block
  stm.step(4096);
  Serial.println("Block Lifted");
  delay(500);

  // Drive backwards with block 10cm
  driveDistance(-10);
  Serial.println("Backed Up 10cm");
  delay(500);

  // Lowers block
  stm.step(-4096);
  Serial.println("Block Lifted");
  delay(500);

  // Open claw release block
  svm.write(90);
  Serial.println("Claw Open");
  delay(500);

  // Drive backwards 1cm
  // driveDistance(-1);
  // Serial.println("Backed Up 1cm");
  // delay(500);

  // Lifts arm no block
  stm.step(6144);
  Serial.println("Arm Lifted");
  delay(500);

  // Closes claw
  svm.write(0);
  Serial.println("Claw Closed");
  delay(500);

  // // Lowers arm on block
  // stm.step(-3328);
  // Serial.println("Arm Lowered");
  // delay(500);

  // // Drive backwards 10cm to rotate block
  // driveDistance(-10);
  // Serial.println("Backed Up 10cm");
  // delay(500);
  while (driveDistance > -10) {
    updatePID(-1500, -1500, true);
    stm.step(-10);
    delay(5);
  }
  updatePID(0, 0, true);
}

































// Testing functions. Uncomment the one you want to test.
//testStepperMotor();
//testServoMotor();
//testRangeSensor();

/*******************************************************************************
 * Testing functions
 *******************************************************************************/

// Test the stepper motor by rotating it 1 revolution clockwise and counterclockwise
// void testStepperMotor() {
//   stm.setSpeed(10);  // Set speed to 10 RPM
//   svm.write(0);
//   while (true) {
//     stm.step(8192);  // Rotate 1 revolution clockwise
//     delay(1000);     // Wait for 1 second
//     stm.step(-8192); // Rotate 1 revolution counterclockwise
//     delay(1000);     // Wait for 1 second
//   }
// }

// Test the servo motor by moving it between 0 and 180 degrees
// void testServoMotor() {
//   while (true) {
//     svm.write(0);    // Move servo to 0 degrees
//     delay(1000);     // Wait for servo to finish moving
//     svm.write(60);  // Move servo to 60 degrees
//     delay(1000);
//   }
// }



/*******************************************************************************
 * Helper functions
 *******************************************************************************/

/*
 * Home a stepper motor by rotating until the limit switch is triggered,
 * then backing off slightly to release the switch and establish a known start position.
 * 
 * @param s1 The stepper motor object to home
 * @param SWITCH_PIN The pin number connected to the limit switch

void findStepperHome(Stepper s1, int SWITCH_PIN) {

  s1.setSpeed(10);  // Set speed to 10 RPM

  // Initialize the limit switch
  pinMode(SWITCH_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(SWITCH_PIN), toggleSwitch, FALLING);

  while (!swPressed) {
    s1.step(5);  // Rotate by a small increment
  }

  s1.step(-10);  // Reverse a small amount to unpress the switch

  // Detach the interrupt to prevent further triggering
  detachInterrupt(digitalPinToInterrupt(SWITCH_PIN));
}

// Interrupt to toggle limit switch
void toggleSwitch() {
  swPressed = true;
}
*/