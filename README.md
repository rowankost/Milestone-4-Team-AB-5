# Milestone 4 - Putting it all together

At Milestone 4, your robot is capable of completing a complex task including autonomous navigation, decision-making, and object manipulation.

**Milestone 4 Mechatronics Team:** Rowan Kost (rowankost), Kamran Shirbacheh (Kamran-ship-it), Mac Jones (macjones98), Muhammed Salehi (msalehi12)

Solution:

Locating the Block:
cam.available(), cam.request(), and cam.read() inside main() turn the robot in small CCW steps (rotateCCW(1)) until the HuskyLens spots an AprilTag and reads its ID.
pointToTag(tag_id) calls rangeAndHeadingToTag(tag_id), (from camera.ino) and makes small rotateCCW turns until the tag is centered.

Driving to the Block:
rangeToTarget(, (from sensors.ino) checks the ultrasonic distance to the target.
driveDistance(rangeToTarget() - 2) (from driving.ino) drives the robot up to the block.

Picking Up and Flipping Twice:
grab_and_lift_block() (from object_manipulation.ino) closes the claw servo (svm.write(0)) and lifts the stepper arm (stm.step(6144)).
find_nearest_edge() (from navigation.ino) finds the closest wall of the 150 cm arena, turns toward it with faceHeadingRad(target_heading), and drives to the edge plus 15 cm (DROP_PAST_CM) using driveDistance(travel_cm).
lower_and_flip_block_twice() (from object_manipulation.ino) opens and closes the claw, moves the stepper arm up and down, and drives backward and forward (-10 cm, +10 cm, +20 cm, -20 cm) to flip the block twice and push it past the edge.

Moving to the Next Block and Returning Home:
A for loop (for (int i = 0; i < 2; i++)) in main() repeats the search, drive, grab, exit, and flip steps for the next block.
returnToStart() (from navigation.ino) calculates the distance and angle back to (0, 0) from robot_pose, turns with faceHeadingRad(target_heading), and calls driveDistance((int)round(dist)) to head back.

<img width="806" height="1051" alt="milestone_4_flowchart" src="https://github.com/user-attachments/assets/57a7d11b-a76c-4ab3-9d89-3ae534b75651" />
