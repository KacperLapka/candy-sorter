# actuators

The two servos of the sorter (milestone M1):

- **feeder** — 360 deg continuous servo on `PIN_SERVO_FEEDER`, driven by pulse
  width (`writeMicroseconds`), ~1500 us = stop. A feed cycle is: rotate for a
  fixed time, then stop (one candy lands in the measurement zone).
- **gate** — 180 deg positional servo on `PIN_SERVO_GATE`, driven by angle
  (`write`). Sets the chute so the candy falls into the bin of the detected
  class.

Both use the arduino-pico `Servo` library (PIO-based, any pin works, up to 8
servos). Failsafe: on I2C error or cycle timeout both servos are stopped.
