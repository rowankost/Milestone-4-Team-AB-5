/* navigation.ino
*  Functions for navigating the robot to April tags using the HuskyLens camera
*  and driving to/from arena edges using dead reckoning.
*
*  @author Matthew Ford
*/

const float ARENA_SIZE = 150.0f;  // Square arena side length
const int DROP_PAST_CM = 15;      // Extra distance past the edge to drop/push block

float edge_theta = 0.0f; // Call edge theta

// Angle to radians to [-PI, PI]
float normalizeAngleRad(float angle) {
  while (angle > PI)  angle -= 2.0f * PI;
  while (angle < -PI) angle += 2.0f * PI;
  return angle;
}

// Rotate to face target_heading [rad] using rotateCCW() 
void faceHeadingRad(float target_heading) {
  float turn_rad = normalizeAngleRad(target_heading - robot_pose.theta);
  int turn_deg = (int)round(turn_rad * 180.0f / PI);

  if (abs(turn_deg) > 0) {
    rotateCCW(turn_deg);
    delay(300);
  }
}

/* Find and approach the specified April tag
*
*  @param tag_id ID number of the desired tag
*  @return 
*     1 = Success
*    -1 = Searched unsuccessfully for a tag for 20 sec
*    -2 = Other error, or lost connection with HuskyLens
*/
TagPose driveToTag(int tag_id) {
  TagPose pose = rangeAndHeadingToTag(tag_id);

  if (pose.status == -2) { pose.status = -2; }
  if (pose.status == -1) { pose.status = -1; }

  // Drive to tag, stopping 16 cm short
  pose = pointToTag(tag_id);
  int travel_distance = (pose.range) - 16;
  driveDistance(travel_distance);
  delay(500);
  return pose;
}

/* Rotate robot to point to the specified April tag
*
*  @param tag_id ID number of the desired tag
*  @return
*     1 = Success
*    -1 = Search unsuccessfully for a tag for 20 sec
*    -2 = Other error, or lost connection with HuskyLens
*/
TagPose pointToTag(int tag_id) {
  TagPose pose;
  long start_time = millis();

  while ((millis() - start_time) < 30000) {
    pose = rangeAndHeadingToTag(tag_id);
    Serial.println(pose.status);
    Serial.println(pose.heading);
    Serial.println(pose.range);
    if (pose.status == -2) {  // HuskyLens error
      pose.status = -2;
    } else if (pose.status == -1) {  // Tag not found
      rotateCCW(2);
      delay(500);
    } else if (pose.status == 1) {  // Tag not centered. Minor adjustment
      if (abs(pose.heading) > 0.5) {
        rotateCCW(pose.heading);
      }
      return pose;
    }
  }
  pose.status = -1;
  return pose;
}

/* Rotate to face the closest wall from current robot_pose and drive past the edge:
*  1 = Top wall    (y = ARENA_SIZE, heading +PI/2)
*  2 = Left wall   (x = ARENA_SIZE, heading 0)
*  3 = Bottom wall (y = 0,          heading -PI/2)
*  4 = Right wall  (x = 0,          heading PI)
*  Starts at (0, 0) = bottom-right corner (+X left, +Y top).
*/
int find_nearest_edge() {
  float dist_top    = ARENA_SIZE - robot_pose.y;  // Wall 1
  float dist_left   = ARENA_SIZE - robot_pose.x;  // Wall 2
  float dist_bottom = robot_pose.y;               // Wall 3
  float dist_right  = robot_pose.x;               // Wall 4

  int chosen_wall = 1;
  float min_dist = dist_top;
  float target_heading = PI / 2.0f;

  if (dist_left < min_dist) {
    min_dist = dist_left;
    chosen_wall = 2;
    target_heading = 0.0f;
  }
  if (dist_bottom < min_dist) {
    min_dist = dist_bottom;
    chosen_wall = 3;
    target_heading = -PI / 2.0f;
  }
  if (dist_right < min_dist) {
    min_dist = dist_right;
    chosen_wall = 4;
    target_heading = PI;
  }

  faceHeadingRad(target_heading);

  // Drive to the wall plus extra distance to clear past the edge
  int travel_cm = max(0, (int)round(min_dist)) + DROP_PAST_CM;
  driveDistance(travel_cm);
  delay(500);

  return chosen_wall;
}

/* Drives back to the starting position (0, 0) using current robot_pose.
 */
void returnToStart(float goal_x = 0.0f, float goal_y = 0.0f) {
  float dx = goal_x - robot_pose.x;
  float dy = goal_y - robot_pose.y;
  float total_dist = sqrt(dx * dx + dy * dy);

  if (total_dist > 1.0f) {
    float target_heading = atan2(dy, dx);
    faceHeadingRad(target_heading);
    driveDistance((int)round(total_dist));
    delay(500);
  }
}
