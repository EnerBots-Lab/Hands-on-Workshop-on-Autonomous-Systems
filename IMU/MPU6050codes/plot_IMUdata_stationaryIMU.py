#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Created on Sat Dec  5 20:31:26 2026

@author: pbarooah
"""

import numpy as np
import pandas as pd
import matplotlib.pyplot as plt

from IPython import get_ipython
get_ipython().run_line_magic('clear', '')

# --------------------------------------------------
# 1. Read data
# --------------------------------------------------

filename = "./imu_data.csv"

df = pd.read_csv(filename)

time = df["time"].to_numpy()

accel_cols = ["ax_g", "ay_g", "az_g"]
gyro_cols = ["gx_ds", "gy_ds", "gz_ds"]

print("======================")
print("some information about the dataframe...")
print(df.info())
print("======================")
print("the dataframe head...")
print(df.head())
print("======================")
print("statistics of the dataframe...")
print(df.describe())

# --------------------------------------------------
# 2. Calculate mean (bias) and standard deviation
#    explicitly using for loops
# --------------------------------------------------



 
N = len(df)

print("\nAccelerometer statistics")
print("------------------------")

for col in accel_cols:

    data = df[col].to_numpy()

    # Calculate mean
    total = 0.0

    for i in range(N):
        total += data[i]

    mean = total / N

    # Calculate sample standard deviation
    sum_squared_deviations = 0.0

    for i in range(N):
        deviation = data[i] - mean
        sum_squared_deviations += deviation**2

    stddev = np.sqrt(sum_squared_deviations / (N - 1))

    print(f"{col}: mean = {mean:.5f} g, std dev = {stddev:.5f} g")


print("\nGyroscope statistics")
print("--------------------")

for col in gyro_cols:

    data = df[col].to_numpy()

    # Calculate mean
    total = 0.0

    for i in range(N):
        total += data[i]

    mean = total / N

    # Calculate sample standard deviation
    sum_squared_deviations = 0.0

    for i in range(N):
        deviation = data[i] - mean
        sum_squared_deviations += deviation**2

    std = np.sqrt(sum_squared_deviations / (N - 1))

    print(f"{col}: mean = {mean:.5f} deg/s, "
          f"std = {std:.5f} deg/s")
    
    
    
    
# --------------------------------------------------
# 3. Plot all accelerometer and gyroscope data
# --------------------------------------------------

fig, ax = plt.subplots(2, 1, figsize=(10, 7), sharex=True)

# Accelerometer
for col in accel_cols:
    ax[0].plot(time, df[col], '.-',label=col)

ax[0].set_ylabel("Acceleration (g)")
ax[0].set_title("Accelerometer measurements")
ax[0].grid(True)
ax[0].legend()

# Gyroscope
for col in gyro_cols:
    ax[1].plot(time, df[col],'.-', label=col)

ax[1].set_xlabel("Time (s)")
ax[1].set_ylabel("Angular velocity (deg/s)")
ax[1].set_title("Gyroscope measurements")
ax[1].grid(True)
ax[1].legend()

plt.tight_layout()
plt.show()



# --------------------------------------------------
# 4. Remove mean from selected components
# --------------------------------------------------

ax_x_zeromean = df["ax_g"] - df["ax_g"].mean()
az_z_zeromean = df["az_g"] - df["az_g"].mean()
gy_y_zeromean = df["gy_ds"] - df["gy_ds"].mean()


# --------------------------------------------------
# 5. Plot zero-mean components
# --------------------------------------------------

fig, ax = plt.subplots(3, 1, figsize=(10, 8), sharex=True)

ax[0].plot(time, ax_x_zeromean,'.-')
ax[0].set_ylabel("Acceleration (g)")
ax[0].set_title("Zero-mean X acceleration")
ax[0].grid(True)

ax[1].plot(time, az_z_zeromean,'.-')
ax[1].set_ylabel("Acceleration (g)")
ax[1].set_title("Zero-mean Z acceleration")
ax[1].grid(True)

ax[2].plot(time, gy_y_zeromean,'.-')
ax[2].set_xlabel("Time (s)")
ax[2].set_ylabel("Angular velocity (deg/s)")
ax[2].set_title("Zero-mean Y angular velocity")
ax[2].grid(True)

plt.tight_layout()
plt.show()

true_z_acc = np.zeros(N,1)
error_z_acc = df['az_g'].to_numpy() -  true_z_acc
sum_e = 0;
for i in range(0,N):
    sum_e = sum_e+error_z_acc[i]
bias_z_acc = sum_e/N
print(bias_z_acc)

    