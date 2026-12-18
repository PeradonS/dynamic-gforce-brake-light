# Dynamic G-Force Emergency Brake Light Indicator

An automotive deceleration safety prototype that translates real-time braking g-force into visual alert thresholds using an ATmega328P microcontroller, MPU-6050 6-axis accelerometer, digital low-pass filtering, and multiplexed hardware displays.

---

## Project Overview

Traditional vehicle brake lights operate strictly as binary on/off indicators: they illuminate whether the driver is gently resting a foot on the pedal or performing a high-speed emergency stop. 

This project prototypes a progressive automotive deceleration warning system developed for CSS 332 (Microcontrollers and Embedded Systems) at Sirindhorn International Institute of Technology (SIIT), Thammasat University. The system captures longitudinal deceleration forces via an MPU-6050 sensor, eliminates road noise through a software-based Exponential Moving Average (EMA) filter, and drives dual 7-segment displays and a multi-tiered LED array to signal braking intensity to trailing drivers.

---

## Key Engineering Features

* 16-bit Accelerometer Data Acquisition: Polls raw acceleration registers from an MPU-6050 sensor via the I2C protocol at a sampling rate of 50 Hz.
* Digital Signal Filtering (DSP): Implements a software-based Exponential Moving Average (EMA) low-pass filter (alpha = 0.25) paired with directional noise deadbands to reject engine vibrations and road bumps without physical analog RC filters.
* Time-Division Multiplexed Parallel Bus: Drives two common-cathode 7-segment displays (displaying deceleration intensity from 00% to 99%) using rapid cycle switching to conserve microcontroller GPIO pins.
* Progressive 3-Tier Visual Warning Array:
  * Tier 1 (21% - 40%): Light Braking / Regenerative Braking
  * Tier 2 (41% - 60%): Moderate Braking
  * Tier 3 (> 60%): Hard Emergency Braking Threshold
* In-Vehicle Road Validation: Tested in live driving conditions inside 2 hybrid passenger vehicles, validating detection of regenerative braking versus hard emergency braking stops from 50 km/h.

---

## Hardware Architecture and Pin Mapping

### Bill of Materials (BOM)

| Component | Specification | Quantity | Interface / Role |
| :--- | :--- | :--- | :--- |
| Microcontroller | ATmega328P (Arduino Uno R3) | 1 | Master Controller / DSP Engine |
| IMU Sensor | MPU-6050 (6-DOF Accel / Gyro) | 1 | I2C Bus (SDA / SCL) |
| Numeric Display | 7-Segment Displays (Common Cathode) | 2 | Multiplexed Parallel Segment Bus |
| Warning Display | High-Brightness Colored LEDs | 6 | Tiered Hazard Indicator Array |
| Switching / Drivers | NPN BJT Transistors / Resistors | - | Display digit sink and current limiting |
| Power Supply | 5V Regulated In-Car USB / Battery | 1 | Breadboard power rail |

### Pin Connection Summary

* MPU-6050:
  * VCC to 5V
  * GND to GND
  * SDA to Arduino A4
  * SCL to Arduino A5
* 7-Segment Bus: Shared segment pins A through G connected to digital GPIOs with digit select pins toggled via NPN transistor switching.
* LED Tier Output: Digital output pins configured with current-limiting resistors (220 ohm / 330 ohm).

---

## Digital Signal Processing (DSP) Logic

Vehicle suspension and engine harmonics introduce high-frequency mechanical noise into raw accelerometer readings. Raw sensor data is smoothed on each cycle using a discrete Exponential Moving Average:

Filtered_Value = (alpha * Raw_Reading) + ((1 - alpha) * Previous_Filtered_Value)

Where:
* Raw_Reading = Calibrated longitudinal acceleration reading
* Filtered_Value = Filtered output acceleration state
* alpha = Smoothing factor (0.25), tuned for rapid response time with noise rejection

### Deceleration State Thresholds

* Deceleration < 20%: Idle / Coasting (Displays off or baseline)
* 21% - 40%: Light Braking / Regenerative Braking (Tier 1)
* 41% - 60%: Moderate Braking (Tier 2)
* Deceleration > 60%: Emergency Braking (Tier 3)

---
