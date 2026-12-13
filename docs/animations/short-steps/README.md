# Short Steps

Open **Movement Control** and select **Short Steps**. Hold **▲** to move forward or **▼** to move backward. Release to stand. The selection applies to the next press on the screen, D-pad or analog stick. Switching styles alone never moves the robot.

**Classic** remains the default. Turning and the firmware's original serial commands are unchanged. The controller sends `forward-short` or `backward-short` when Short Steps is selected.

<p>
  <img src="walk-selector.jpg" alt="Movement Control with Short Steps selected above the arrows" width="46%">
  <img src="short-steps.gif" alt="Original, slower Short Steps gait in the Sesame simulator, seen from above" width="49%">
</p>

[Watch the earlier, slower version](short-steps.mp4) · [Download the simulator project](short-steps-simulator.zip) · [View the firmware](../../../firmware/sesame-firmware-main/movement-sequences.h#L354)

## Try it in the simulator

1. Extract the ZIP and open the [Sesame simulator](https://sesame-sim.aperobotics.io/).
2. Select **Upload Project** and choose the folder containing `sesame.ino` and `movement-sequences.h`.
3. Click **Compile** and wait for the startup message. Click **Stand**, then **Walk**. After the cycle finishes, click **Backward**.
4. Look for `WALK FWD - SHORT STEPS` and `WALK BACK - SHORT STEPS` in the serial monitor. Click **Compile** again to start from the origin. **Reset** can reload the stock walk.

The ZIP maps both simulator buttons to Short Steps. It uses simulator pins and neutral calibration. For a physical robot, use the [main firmware](../../../firmware/sesame-firmware-main/) and your local configuration.

## Timing and motion

Each half-step lifts a diagonal pair, swings those feet, pushes with the other pair, then sets both feet down. Reversing flips the hip swing and moves the rear servo first in each pair. The last half-step centers the hips. Each hip moves up to 12° from standing and each knee moves 23°.

At the default settings, each half-step takes eight servo writes spaced 20 ms apart and three waits of 15, 10 and 15 ms. That gives a nominal 400 ms per complete cycle, down from 700 ms. Startup, display and controller processing can add time. The GIF and MP4 above show the earlier version. Use the ZIP to try the current gait.
