# Car Line Follower

An Arduino robot car that follows a black line on a light floor, moves along an obstacle when the line stops, and stops by itself at the finish.

It uses six infrared sensors and a **PD controller**, so the car corrects its direction smoothly instead of just turning left or right.

![The car following the line on the real track](demo/car.gif)

*The real car on the track, in two parts, shown at double speed. The background is covered to protect people's privacy. [Normal-speed video with sound (MP4)](demo/car.mp4).*

## What the car does

1. **Waits for the start signal.** The car stays still until its light sensor (LDR) detects the start lamp.
2. **Follows the line.** Six infrared sensors measure how far the line is from the center. The PD controller changes the speed of each wheel.
3. **Finds the line again.** If all sensors lose the line, the car turns toward the side where it last saw it.
4. **Moves along an obstacle.** If there is no line and the ultrasonic sensor sees an object closer than 20 cm, the car stays beside it until it finds the line again. It does this once per run.
5. **Stops at the end.** When five or six sensors see black, the car moves forward, waits 5 seconds, turns, and stops.

## Hardware

<img src="images/parts.jpg" alt="Box with the car parts: Arduino Uno, motor driver, sensor boards, motors and wheels" width="380">

- Arduino Uno
- L298N motor driver
- Two DC gear motors with wheels, and a caster wheel
- Wooden chassis
- Battery holder

### Sensors

The car uses two types of sensors to drive:

| Sensor | Quantity | Role |
|---|---|---|
| Infrared | 6 | See the black line under the car |
| Ultrasonic | 1 | Measures the distance to an obstacle beside the car |

A small light sensor (LDR) is used only at the beginning: the car starts when the lamp is detected.

## How we built it

**1. Test the sensors on a breadboard.** We first connected infrared sensors and an ultrasonic sensor to the Arduino. The screen and the servo motor in this photo are not used by the final code.

<img src="images/first-test.jpg" alt="Infrared sensors, ultrasonic sensor, screen and servo connected to an Arduino on breadboards" width="640">

**2. Assemble the car.** The motors, the boards and the battery are on the chassis, with the sensor bar at the front. This early version had four infrared sensors.

<img src="images/car-front.jpg" alt="Front view of the car with four infrared sensors" width="380">

**3. Add two more sensors.** One infrared sensor on each end of the bar helps the car see sharp turns.

<img src="images/sensors.jpg" alt="Sensor bar with six infrared sensors above a black line" width="640">

**4. Test on the track.**

<img src="images/car-top.jpg" alt="Top view of the car following the line" width="380">

### Wiring

![Wiring between the sensors, the Arduino, the motor driver and the motors](images/wiring.svg)

| Part | Arduino pins |
|---|---|
| Left motor | `ENA` 3, `IN1` 10, `IN2` 11 |
| Right motor | `ENB` 5, `IN3` 8, `IN4` 9 |
| Infrared sensors, left to right | 12, A0, A1, A2, A3, 2 |
| Ultrasonic sensor | Trigger 7, echo 6 |
| Light sensor | A4 |

## Upload the code

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. In **Library Manager**, install **NewPing**.
3. Open `winer.ino`. If the IDE asks to move it into a folder named `winer`, accept.
4. Choose **Arduino Uno** and your port, then click **Upload**.

## How the PD controller works

Each sensor has a weight, from the far left to the far right:

```
-50   -15   -5   5   15   50
```

The error is the average weight of the sensors that see the line. Zero means the car is centered.

```
correction  = Kp * error + Kd * (error - lastError)
left speed  = baseSpeed + correction
right speed = baseSpeed - correction
```

| Setting | Value | Effect |
|---|---|---|
| `Kp` | 3.5 | Strength of the correction |
| `Kd` | 10 | Reaction to fast changes |
| `baseSpeed` | 130 | Normal speed, out of 255 |

These values depend on the motors, the battery and the track, so another car will need its own tuning.

## Known limitations

- Any black mark wide enough for five sensors, such as a line crossed sideways, is treated as the finish.
- The car follows an obstacle only on its right side.

## Authors

- [HalimaElAhrami](https://github.com/HalimaElAhrami)
- [Alex (Yassine)](https://github.com/alexcodes-cloud)
- [AbdoInsane](https://github.com/AbdoInsane)
