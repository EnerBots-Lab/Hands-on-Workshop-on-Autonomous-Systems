1. Run the ..._Basic code by uploading to the IMU. Serial monitor will show the accelerometer data (specific forces in the 3 body axes) and gyroscope data (angular velocities in the 3 body axes).

Run the Arduino code while keeping the IMU on a flat stationary surface before the next step:

2. Run the python script MPU6050_datalogging.py to save the data onto your laptop. This will create the imu_data.csv file. Then run the plot_IMUdata_stationaryIMU.py file, which will plot the data and also compute the mean (bias) and standard deviation of the measurements. 

3. Upload the second Arduino sketch ...withBiasCorrection. It calculates the gyro bias during set up and corrects for the bias in the loop function. Notice the residual random (zero-mean) error 