load FlightData.mat
Ts = 0.01;
gamma=0.7;

% alpha = 0.05;
alpha = gamma*Ts/(1-gamma);