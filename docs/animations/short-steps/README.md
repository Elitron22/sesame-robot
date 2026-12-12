# Short Steps

Open **Movement Control** in the web controller and select **Classic** for the original walk or **Short Steps** for a shorter stride. Hold **▲** to walk and release it to stand. The selection applies to the next forward press on the screen or gamepad. Switching styles alone never moves the robot.

The controller starts in **Classic**. Reverse and turns are unchanged. The serial commands `run walk` and `rn wf` still use Classic.

<p>
  <img src="walk-selector.jpg" alt="Movement Control with Short Steps selected above the arrows" width="46%">
  <img src="short-steps.gif" alt="Ten cycles of Short Steps in the Sesame simulator, seen from above" width="49%">
</p>

[Watch the MP4](short-steps.mp4) · [Download the simulator project](short-steps-simulator.zip) · [View the firmware](../../../firmware/sesame-firmware-main/movement-sequences.h#L354)

## Try it in the simulator

1. Extract the ZIP and open the [Sesame simulator](https://sesame-sim.aperobotics.io/).
2. Select **Upload Project** and choose the folder containing `sesame.ino` and `movement-sequences.h`.
3. Click **Compile** and wait for the startup message. Click **Stand**, then **Walk**.
4. Look for `WALK FWD - SHORT STEPS` in the serial monitor. Click **Compile** again to start from the origin. **Reset** can reload the simulator's stock walk.

The ZIP demonstrates Short Steps directly with the simulator’s **Walk** button. It uses simulator pins and neutral servo trims. For a physical robot, use the [main firmware](../../../firmware/) with your board's pins and servo calibration.

## How the gait works

Sesame lifts one diagonal pair of feet while the other pair pushes in two stages. Both pairs touch down before the next lift. The last half-step centers the hips so the robot finishes standing.

In `runShortSteps()`, `swing` limits each hip to 10° either side of its standing angle, reducing the maximum sweep from 90° to 20°. The `lift` setting moves the knee servos through 23° instead of 45°.

The preview shows ten cycles with `frameDelay = 100` ms and `motorCurrentDelay = 20` ms. In this run the robot advanced about one grid square, drifted roughly one eighth of a square to screen right and finished within about 2° of its starting heading. These estimates come from the overhead view. The gait has not been tested on hardware.
