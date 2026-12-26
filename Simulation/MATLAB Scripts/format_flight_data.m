
% @file Simulation/MATLAB Scripts/format_flight_data.m
% @authors Shivani Palanikumar
% @brief This file converts flight data from RocketPy (in csv format)
% into a timeseries that can be used by Simulink.

% to run: 
% addpath(fullfile(pwd, 'Simulation', 'Matlab Scripts')); 
% format_flight_data

% timeseries will be in the MATLAB workspace as accel_ts, gyro_ts, baro_ts, and env_ts.


script_dir = fileparts(mfilename('fullpath'));
repo_root  = fileparts(fileparts(script_dir));
data_dir   = fullfile(repo_root, 'Simulation', 'Flight Data');

accelerometer = readtable(fullfile(data_dir, 'accelerometer.csv'));
gyroscope     = readtable(fullfile(data_dir, 'gyroscope.csv'));
barometer     = readtable(fullfile(data_dir, 'barometer.csv'));
flight_data   = readtable(fullfile(data_dir, 'flight_data.csv'));

% Accelerometer
t_acc = accelerometer.t(:);
acc_data = [zeros(size(t_acc)), accelerometer.ax(:), accelerometer.ay(:), accelerometer.az(:)];
accel_ts = timeseries(acc_data, t_acc);
accel_ts.Name = 'Accelerometer';

% Gyroscope
t_gyr = gyroscope.t(:);
gyr_data = [zeros(size(t_gyr)), gyroscope.wx(:), gyroscope.wy(:), gyroscope.wz(:)];
gyro_ts = timeseries(gyr_data, t_gyr);
gyro_ts.Name = 'Gyroscope';

% Barometer
t_bar = barometer.t(:);
bar_data = [zeros(size(t_bar)), barometer.pressure(:)];
baro_ts = timeseries(bar_data, t_bar);
baro_ts.Name = 'Barometer';

% Altitude and Temperature
t_env = flight_data.Time_s(:);
env_data = [zeros(size(t_env)), flight_data.Altitude_m(:), flight_data.Temperature_K(:)];
env_ts = timeseries(env_data, t_env);
env_ts.Name = 'Environment';

% Export to MATLAB
assignin('base', 'accel_ts', accel_ts);
assignin('base', 'gyro_ts', gyro_ts);
assignin('base', 'baro_ts', baro_ts);
assignin('base', 'env_ts', env_ts);

