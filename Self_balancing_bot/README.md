# Self Balancing Bot

This directory contains different implementations and experimental variants of the Arduino-based self-balancing robot control system. The implementations are organized based on the PID controller configuration, IMU bias correction, low-pass filtering, and integral anti-windup mechanism.

## Circuit diagram

<p align="center">
  <img src="./docs/Circuit_diagram.svg"
       alt="Self Balancing Bot Circuit Diagram"
       width="800">
  <br>
</p>

---

## Folder Structure

| Folder | Description |
|---|---|
| `IMU_Calibration` | IMU calibration and save the bias data in EEPROM. |
| `Load_biasData` | Programs for loading previously calibrated IMU bias data from EEPROM. |
| `P_NoBiasCorrection_NoLPF` | P controller without bias correction and low-pass filtering. |
| `P_wBiasCorrection_NoLPF` | P controller with bias correction but without low-pass filtering. |
| `P_wBiasCorrection_wLPF` | P controller with bias correction and low-pass filtering. |
| `PD_NoBiasCorrection_NoLPF` | PD controller without bias correction and low-pass filtering. |
| `PD_wBiasCorrection_NoLPF` | PD controller with bias correction but without low-pass filtering. |
| `PD_wBiasCorrection_wLPF` | PD controller with bias correction and low-pass filtering. |
| `PID_NoBiasCorrection_NoLPF` | PID controller without bias correction and low-pass filtering. |
| `PID_wBiasCorrection_NoLPF` | PID controller with bias correction but without low-pass filtering. |
| `PID_wBiasCorrection_wLPF` | PID controller with bias correction and low-pass filtering. |
| `PID_wBiasCorrection_wLPF_wAntiWindup` | PID controller with bias correction, low-pass filtering, and anti-windup mechanism. |

## Naming Convention

The folder names follow a consistent naming convention to identify the control system configuration.

### 1. Controller Type

- `P` – Proportional controller.
- `PD` – Proportional-Derivative controller.
- `PID` – Proportional-Integral-Derivative controller.

### 2. IMU bias Correction

- `wBiasCorrection` – With IMU bias correction.
- `NoBiasCorrection` – Without IMU bias correction.

### 3. Low-Pass Filtering

- `wLPF` – With low-pass filtering.
- `NoLPF` – Without low-pass filtering.

### 4. Anti-Windup

- `wAntiWindup` – With anti-windup mechanism to mitigate integral windup in the PID controller.

## Experimental Objective

The different implementations are intended for comparative evaluation of the self-balancing robot's control performance under different configurations.

The variations allow investigation of:

- The effect of different controller structures (P, PD, and PID).
- The influence of IMU bias correction on balancing performance.
- The effect of low-pass filtering on sensor noise and control response.
- The contribution of anti-windup to PID controller performance.



---