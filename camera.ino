/* camera.ino
*  Functions for communicating with the HuskyLens camera
*
*  @author Matthew Ford
*/



// Print a HuskyLens result
void printResult(HUSKYLENSResult result) {
  if (result.command == COMMAND_RETURN_BLOCK) {
    Serial.println(String() + F("Block:xCenter=") + result.xCenter + F(",yCenter=") + result.yCenter + F(",width=") + result.width + F(",height=") + result.height + F(",ID=") + result.ID);
  } else if (result.command == COMMAND_RETURN_ARROW) {
    Serial.println(String() + F("Arrow:xOrigin=") + result.xOrigin + F(",yOrigin=") + result.yOrigin + F(",xTarget=") + result.xTarget + F(",yTarget=") + result.yTarget + F(",ID=") + result.ID);
  } else {
    Serial.println("Object unknown!");
  }
}

/* Get the X coordinate of a specified object in the HuskyLens view.
*
*  This function requires HUSKLENS cam to be defined as a global variable.
*
*  @param obj_id ID of the target object
*  @return
*     x coordinate (between 0-360) of desired object, if found.
*    -1 if object not found
*    -2 if other communication error
*/
int getObjCenterX(int obj_id) {
  HUSKYLENSResult result;

  if (!cam.request()) {
    return -2;  // Communication error
  }

  while (cam.available()) {
    result = cam.read();  // Check next available block
    if (result.ID == obj_id) {
      return result.xCenter;
    }
  }

  return -1;  // Object not found
}

int getObjCenterY(int obj_id) {
  HUSKYLENSResult result;

  if (!cam.request()) {
    return -2;  // Communication error
  }

  while (cam.available()) {
    result = cam.read();  // Check next available block
    if (result.ID == obj_id) {
      return result.yCenter;
    }
  }

  return -1;  // Object not found
}

/* Estimate distance to tag based on apparent size
*
*  @param tag_id ID of the desired tag
*  @return
*     Estimated distance and heading to desired tag (cm), if found
*     -1 if tag not found
*     -2 if other communication error
*/
TagPose rangeAndHeadingToTag(int tag_id) {
  HUSKYLENSResult result;
  TagPose pose;

  if (!cam.request()) {
    pose.status = -2;  // Communication error
  }

  //Finding Range and Heading
  while (cam.available()) {
    result = cam.read();  // Check next available block
    if (result.ID == tag_id) {
      pose.status = 1;                                       //Status of HuskyLens
      pose.range = (3489 / result.height) - 3;               // Range to tag. Based on experimental data
      pose.heading = 0.1964567786 * (160 - result.xCenter);  // Heading to tag. Based on experimental data
      return pose;
    }
  }
  pose.status = -1;  // Object not found
  return pose;
}
