%% Parameters
mB = 2.0472; 
mw = 0.1255;
hw = 0.04105;
l = .07253;
IB = 0.009;
Iw = 1.463e-4;
g = 9.81;
Ts = 1e-3;
c = 1; % controller aggressiveness constant

% Max wheel torque comes from the plant model: motor constant times the VESC current limit
load_system('robot_plant');
plantWs = get_param('robot_plant', 'ModelWorkspace');
tMax = getVariable(plantWs, 'wheel_Kt') * getVariable(plantWs, 'vesc_current');

%% Pitch Model
% From derivation
M0 = [(mB+mw)*hw^2+Iw, mB*hw*l; mB*hw*l, mB*l^2+IB];
Kq = [0, 0; 0, mB*g*l];
B = [1; -1];

% A and B matrices for LQR
A = [zeros(2) eye(2); M0\Kq, zeros(2)];
Bx = [zeros(2,1); M0\B];

% Q and R setup
% Setting Brysons
dMax = .10;
vMax = 0.4;
thetaMax = dMax/hw; 
phiMax = .0415 * pi;
thetaDotMax = vMax/hw;
phiDotMax = 1.5;
q1 = 1/thetaMax^2;
q2 = 1/phiMax^2;
q3 = 1/thetaDotMax^2;
q4 = 1/phiDotMax^2;

% Forming Q and R
Q = diag([q1,q2,q3,q4]);
R = 1/tMax^2;
R = c*R;

% LQR
[K, S, P] = lqr(A, Bx, Q, R);

%% Run Sim
% Run settings stay below this line. The model reruns everything above it each time a
% simulation starts
K
P

forceStart = 1;     % N
forceEnd = 8;       % N
forceStep = 1;      % N
pushDuration = 1;   % s
runTime = 8;        % s

pushForce = forceStart:forceStep:forceEnd;
dataTable = pushSweep(K, tMax, pushForce, pushDuration, runTime)

%% Variable Sweep (optional)
% Redesigns the LQR for each value of one variable above and finds the biggest push it survives
runVariableSweep = false;
sweepName = "dMax";
sweepValues = [0.07 0.10 0.15];

if runVariableSweep
    [sweepTable, sweepRuns] = variableSweep(sweepName, sweepValues, tMax, pushForce, pushDuration, runTime)
end
