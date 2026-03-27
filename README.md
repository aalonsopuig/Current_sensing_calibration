# Current Sensing Calibration Tool

## Overview

This program provides a standalone calibration tool for analog current measurement systems based on Hall-effect sensors (e.g. ACS712), combined with external analog conditioning circuits (voltage dividers, filters, peak detectors, etc.).

It is designed to run on an Arduino board and stream measurement data via Serial for analysis on a PC.

---

## Objectives

The tool allows full characterization of the current measurement chain:

- Sensor + analog conditioning + ADC (Aref = 3.3V)
- Determination of the offset at 0 A (baseline)
- Measurement under known current loads
- Estimation of system sensitivity (ADC counts per Ampere)
- Evaluation of signal behavior:
  - Instantaneous value
  - Averaged value (noise reduction)
  - Peak value (useful for pulsating loads)

---

## Typical Use Case

This tool is especially useful in systems with:

- Servo motors
- Pulsating current consumption due to PWM
- Analog peak detection circuits to capture current envelope

---

## Output Data

At a fixed interval (~50 ms), the program outputs:

- Instantaneous ADC value
- Averaged ADC value
- Peak ADC value (over a window)
- Instantaneous voltage
- Averaged voltage
- Peak voltage

Example output:

`ADC: 512 | AVG: 510.2 | PEAK: 530 | V: 1.650 | Vavg: 1.645 | Vpeak: 1.710`


This data can be:

- viewed in the Serial Monitor
- logged for offline analysis (e.g. Excel, Python)

---

## Hardware Setup

- Arduino board
- Hall-effect current sensor (e.g. ACS712)
- Optional analog conditioning:
  - RC filter
  - peak detector
  - voltage divider
- External reference voltage:
  - **Aref = 3.3V (required)**

⚠️ Important: Ensure the AREF pin is connected to a stable 3.3V reference before running the program.

---

## Configuration Parameters

```cpp
const int CURRENT_PIN = A5;
const int NUM_SAMPLES = 50;
const int PEAK_WINDOW = 100;
```

- CURRENT_PIN: Analog input connected to the sensor
- NUM_SAMPLES: Number of samples used for averaging
- PEAK_WINDOW: Number of samples used for peak detection

## Measurement Model

The system can be calibrated using a linear model:

```
I_mA = (adc - offset) * k
```

Where:

- `adc`: measured ADC value
- `offset`: ADC value at 0 A
- `k`: calibration constant (mA per ADC count)

## Usage Procedure

- Upload the program to the Arduino
- Open Serial Monitor (115200 baud)
- With no current: record baseline (offset)
- Apply known current loads: record ADC values
- Calculate constant `k` based on screen outputs. The constant `k` can be used to convert ADC readings into current values in milliamperes.
- Validate measurements under real conditions