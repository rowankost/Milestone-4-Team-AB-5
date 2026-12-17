/* TME 441
*  Milestone 4 - Object manipulation
*
*  This is the code to flip the cubes via the servo and stepper motors.
*
*  @initial author Matthew Ford
*  @additional code written by Team AB-5
*  @version 2026
*/


// Establish variables
int range;

// int main() {
//   init();

//   // Initialize communication interfaces
//   Serial.begin(115200);  // USB serial for debugging

//   range = rangeToTarget();

//   svm.attach(46, 500, 2500);
//   stm.setSpeed(20);  // Set speed to 20 RPM
  
//   // Opens claw
//   svm.write(90);     
//   //Serial.println("Claw Open");
//   delay(1000);

//   // Drives to block
//   if (range > 3) {  
//     driveDistance(range - 3);
//     //Serial.println("Driving to Block");
//   }
//   delay(500);
//   grab_and_lift_block();

//   lower_and_flip_block();
// }
  

/*grab_and_lift_block
*  
* Grabs block and lifts it off the ground
*
*/ 
int grab_and_lift_block(){
  // Closes claw on block
  svm.write(0);    
  //Serial.println("Claw Closed");
  delay(500);

  // Lifts block
  stm.step(6144);  
  //Serial.println("Block Lifted");
  delay(500);
}

/*lower_and_flip_block
*  
* Lowers and flips block 90 degrees
*
*/ 
int lower_and_flip_block_twice(){

  // Open claw release block
  svm.write(90);       
  //Serial.println("Claw Open");
  delay(500);

  // Closes claw
  svm.write(0);       
  //Serial.println("Claw Closed");
  delay(500);

   // Lower arm no block
  stm.step(-3328);  
  //Serial.println("Block Lowered");
  delay(500);

  // Drive backwards 10cm to rotate block
  driveDistance(-10);  
  //Serial.println("Backed Up 10cm");
  delay(500);

  // Lifts arm no block
  stm.step(3328);      
  //Serial.println("Arm Lifted");
  delay(500);

  // Drive forwards 10cm to reengage block
  driveDistance(10);  
  //Serial.println("Moved Forward 10cm");
  delay(500);

  // Lowers arm on block
  stm.step(-3328);     
  //Serial.println("Arm Lowered");
  delay(500);

  // Drive backwards 10cm to rotate block
  driveDistance(-10);  
  //Serial.println("Backed Up 10cm");
  delay(500);

  // Lowers arm to bottom
  stm.step(-2816);     
  //Serial.println("Arm Lowered");
  delay(500);

  // Drive forwards 20cm to push out block
  driveDistance(20);  
  //Serial.println("Moved Forward 20cm");
  delay(500);

  // Drive backwards 20cm to disengage from block
  driveDistance(-20);  
  //Serial.println("Backed Up 20cm");
  delay(500);
}
