/*
===============================================================================
Program:  Current_sensing_calibration.ino
Version:  1.0.0
Author:   Alejandro Alonso Puig + GPT
Date:     2026-03-24
License:  Apache 2.0
-------------------------------------------------------------------------------
Description:

Standalone calibration tool for analog current measurement systems based on
Hall-effect sensors (e.g. ACS712) combined with external analog conditioning
(dividers, filters, envelope detectors, etc.).

This program is intended to run on a separate Arduino board and stream
measurement data to a PC via Serial for analysis.

Objectives:

- Characterize the complete current measurement chain as a whole:
  sensor + analog conditioning + ADC (Aref = 3.3V)
- Determine the real offset at 0 A (ADC baseline)
- Measure system response under known current loads
- Estimate effective sensitivity (ADC counts per Ampere)
- Evaluate signal stability and behavior:
  - instantaneous reading
  - averaged reading (noise reduction)
  - peak reading (useful with pulsating loads and envelope detectors)
- Support calibration of conversion functions such as:
    I_mA = (adc - offset) * k

Typical use case:

Servo-driven systems where current consumption is highly pulsating due to
internal PWM, and where external analog conditioning (e.g. peak detector)
is used to make current observable at ADC level.

Output:

The program prints, at a fixed interval:
- Instantaneous ADC value
- Averaged ADC value
- Peak ADC value over a window
- Corresponding voltages (based on Aref = 3.3V)

The data can be captured from the Serial Monitor or logged for later analysis.

===============================================================================
*/

const int CURRENT_PIN = A5;

// Configuración
const int NUM_SAMPLES = 50;       // para media
const int PEAK_WINDOW = 100;      // muestras para pico

// Variables
int samples[NUM_SAMPLES];
int peakBuffer[PEAK_WINDOW];

int sampleIndex = 0;
int peakIndex = 0;

void setup()
{
    Serial.begin(115200);
    analogReference(EXTERNAL);  // Aref = 3.3V (IMPORTANTE)
}

void loop()
{
    int adc = analogRead(CURRENT_PIN);

    // --- Buffer para media ---
    samples[sampleIndex] = adc;
    sampleIndex = (sampleIndex + 1) % NUM_SAMPLES;

    // --- Buffer para pico ---
    peakBuffer[peakIndex] = adc;
    peakIndex = (peakIndex + 1) % PEAK_WINDOW;

    // --- Calcular media ---
    long sum = 0;
    for (int i = 0; i < NUM_SAMPLES; i++)
        sum += samples[i];

    float avg = sum / (float)NUM_SAMPLES;

    // --- Calcular pico ---
    int peak = 0;
    for (int i = 0; i < PEAK_WINDOW; i++)
    {
        if (peakBuffer[i] > peak)
            peak = peakBuffer[i];
    }

    // --- Convertir a voltaje ---
    float voltage = (adc * 3.3f) / 1023.0f;
    float avgVoltage = (avg * 3.3f) / 1023.0f;
    float peakVoltage = (peak * 3.3f) / 1023.0f;

    // --- Output ---
    Serial.print("ADC: ");
    Serial.print(adc);

    Serial.print(" | AVG: ");
    Serial.print(avg, 1);

    Serial.print(" | PEAK: ");
    Serial.print(peak);

    Serial.print(" | V: ");
    Serial.print(voltage, 3);

    Serial.print(" | Vavg: ");
    Serial.print(avgVoltage, 3);

    Serial.print(" | Vpeak: ");
    Serial.println(peakVoltage, 3);

    delay(50);
}
