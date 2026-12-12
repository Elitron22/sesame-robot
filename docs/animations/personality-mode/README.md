# Personality Mode

Turn on **System → Personality Mode** in the controller. Choose **Stand** for the full sequence. The switch stays in sync when you reload the page and defaults to off when the robot restarts.

| Time since the last command finished | Simulator demo | Gesture |
|---|---|---|
| 10 seconds | 1 s | Look both ways, starting on a random side |
| 30 seconds | 3 s | Shift weight slightly to the left or right |
| 1 minute | 6 s | Stretch the front legs and squint |
| 3 minutes | 18 s | Yawn and dip slightly |
| 5 minutes | 30 s | Close the eyes, show zZ and hold a low pose |

![OLED expressions rendered from the firmware with the long pauses removed](personality-oled.gif)

Send a command such as **Wave** to interrupt any gesture, including sleep. Sesame carries out that same command and restarts the timer. Turning the mode off also cancels the gesture. Sleep is a pose and the controller stays connected.

The firmware checks the last commanded angles of all eight servos. Only the standing pose allows leg gestures. In **Rest** or a different manual pose, only the face changes. Idle gestures use up to 15° of knee movement and never command a hip rotation or a step. Test on a level surface away from edges, since real feet can still slip.

## Try the simulator

1. Extract the [demo ZIP](personality-simulator.zip). In the [Sesame simulator](https://sesame-sim.aperobotics.io/), select **Upload Project** and choose the folder containing `sesame.ino` and `movement-sequences.h`.
2. Click **Compile**. The demo starts in **Stand** with Personality Mode enabled. Only the waiting times are accelerated. Watch the servos and the serial monitor for `look`, `shift`, `stretch`, `yawn` and `sleep`.
3. After `Eyes closed`, click **Wave** once. Check for `Personality: awake`, a wave, and the next idle cycle. Try **Rest** to see the same events with the legs still.

The demo bundles [personality.h](../../../firmware/sesame-firmware-main/personality.h) into the movement header for the two-file editor. Use the full firmware on the board. The simulator reports eye and mouth changes over serial and does not emulate the OLED or the Wi-Fi controller.

## Controller API

- Read `personalityMode` with `GET /getSettings`.
- Use `GET /setSettings?personalityMode=1` to enable or `GET /setSettings?personalityMode=0` to disable.
- Read `personalityMode` and `asleep` with `GET /api/status`. Polling status or settings leaves the timer alone.
