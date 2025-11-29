% close all;
% clear all;

m = 0.027;                  % Mass
g = 9.81;                   % Gravitational acceleration
d = 0.046;                  % Distance from center of mass to rotor axis
k = 1.9796E-9;           % Lift constant
b =  2.5383E-11;         % Drag constant

J_x = 1.1463e-5;
J_y = 1.6993e-5;
J_z = 2.9944e-5;

gamma = 0.85;
Ts = 0.01;
alpha = gamma*Ts/(1-gamma)
Kp = -10000;

A = [0 0 1 0 0;  %phi
    0 0 0 1 0;  %th
    0 0 0 0 0;  %w_x
    0 0 0 0 0;  %w_y
    0 0 0 0 0;];%w_z

c_x = d/(sqrt(2)*J_x);
c_y = d/(sqrt(2)*J_y);
c_z = b/(k*J_z);

B = [0 0 0 0;
    0 0 0 0;
    -c_x -c_x c_x c_x;
    -c_y c_y c_y -c_y;
    -c_z c_z -c_z c_z]

% sprintf('{%.20f, %.20f, %.20f, %.20f, %.20f}',B(:,1))

thrustConv = 1; % (0.06/4*g/65536);
B = B*thrustConv;

%Q = diag([100, 100, 8000, 8000, 10]);
Q = diag([1, 1, 10, 10, 1]);
%Q = diag([500, 500, 1000, 1000, 10]);
R = 0.001*diag([1, 1, 1, 1]);

[Kd,S,e] = lqrd(A,B,Q,R,Ts);
Kd
sprintf('{%.20f, %.20f, %.20f, %.20f, %.20f}',Kd(1,:))