# Crazyflie Quadrotor Control System

A complete control system for the Crazyflie 2.0 nano quadrotor, featuring Linear Quadratic Regulator (LQR) design with complementary sensor fusion for attitude stabilization.

## Features
- **Model-Based Design**: Complete quadrotor dynamics in Simscape (translational + rotational)
- **LQR Controller**: Optimal state feedback controller for hovering stabilization
- **Sensor Fusion**: Complementary filter combining accelerometer and gyroscope data
- **Real-Time Implementation**: C code with FreeRTOS task scheduling and semaphore synchronization
- **Validation**: Simulation results matched with real flight test data

## System Architecture

### 1. Orientation Estimation
- Accelerometer: Roll/pitch estimation from gravity vector
- Gyroscope: Angular velocity integration
- Complementary filter: `θ(k) = (1-γ)θ_accel + γ(θ(k-1) + Ts·ω_gyro)` with γ=0.85

### 2. Plant Modeling
- **Configuration**: X-configuration quadrotor
- **States**: Roll (φ), pitch (θ), roll rate, pitch rate, yaw rate
- **Inputs**: Individual motor thrusts (T₁, T₂, T₃, T₄)
- **Dynamics**: Euler equations with aerodynamic drag and gyroscopic effects

### 3. LQR Controller
- **Linearization**: Around hovering equilibrium point
- **Cost Function**: Balances state tracking (Q) vs control effort (R)
- **Control Law**: u = -K_d·x + baseThrust

### 4. Real-Time Tasks
- Complementary filter task: Priority HIGH
- LQR control task: Priority MEDIUM
- Mutex semaphores for shared variable protection

  ## Results

### Simulation Performance
- **Settling Time**: < 0.5 seconds for roll/pitch step responses
- **Overshoot**: 0% (critically damped)
- **Steady-State Error**: 0°
- **Disturbance Rejection**: Recovery within 0.5-1 second

### Real Flight Performance
- **Hovering Stability**: ±2-5° oscillations around setpoint
- **Disturbance Recovery**: 1-2 seconds
- **Control Frequency**: 100 Hz maintained

## Team
- Carolina Brock
- David Cazzaniga
- Gabriele Beltrami
- Lorenzo Ghessi

Group 29 - SSY191 - Chalmers University of Technology
