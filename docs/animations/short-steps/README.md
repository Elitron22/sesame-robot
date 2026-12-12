# Short Steps

Short Steps is Sesame's default forward walk. Hold **▲** on the controller to walk and release it to stand. The serial commands `run walk` and `rn wf` also run the gait. Reverse and turning motions are unchanged.

![Ten cycles of Short Steps in the Sesame simulator, seen from above](short-steps.gif)

[Watch the MP4](short-steps.mp4) · [Download the simulator project](short-steps-simulator.zip) · [View the firmware](../../../firmware/movement-sequences.h#L326)

## Try it in the simulator

1. Extract the ZIP and open the [Sesame simulator](https://sesame-sim.aperobotics.io/).
2. Select **Upload Project** and choose the folder containing `sesame.ino` and `movement-sequences.h`.
3. Click **Compile** and wait for the startup message. Click **Stand**, then **Walk**.
4. Look for `WALK FWD - SHORT STEPS` in the serial monitor. Click **Compile** again to start from the origin. **Reset** can reload the simulator's stock walk.

The ZIP uses the simulator's pin assignments and neutral servo trims. For a physical robot, use the [main firmware](../../../firmware/) with your board's pins and servo calibration.

## How the gait works

Sesame lifts one diagonal pair of feet while the other pair pushes in two stages. Both pairs touch down before the next lift. The last half-step centers the hips so the robot finishes standing.

In `runWalkPose()`, `swing` limits each hip to 10° either side of its standing angle, reducing the maximum sweep from 90° to 20°. The `lift` setting moves the knee servos through 23° instead of 45°.

The preview shows ten cycles with `frameDelay = 100` ms and `motorCurrentDelay = 20` ms. In this run the robot advanced about one grid square, drifted roughly one eighth of a square to screen right and finished within about 2° of its starting heading. These estimates come from the overhead view. The gait has not been tested on hardware.
