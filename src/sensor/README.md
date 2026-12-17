# sensor

Wrapper around the AMS AS7262 6-channel visible spectral sensor (I2C, `0x49`).

Responsibilities (milestone M3):

- init over `Wire` at 100 kHz, verify the sensor answers as AS7262
- one-shot read of all 6 channels (V, B, G, Y, O, R)
- detect "no candy in the measurement zone" (milestone M2/M4 failsafe)
- report I2C errors so the main loop can stop the servos (acceptance #6)

Driver: either the SparkFun AS726x library (add to `lib_deps`) or a minimal
own driver — README.md section 4 leaves this open.
