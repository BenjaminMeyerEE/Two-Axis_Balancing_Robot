%% LQR Design
MATLAB_Derivation

%% Push Sweep
forceStart = 7;     % N
forceEnd = 12;       % N
forceStep = .25;      % N
pushDuration = .1;   % s
runTime = 8;        % s
maxWorkers = 3;     % most simulations running at once

pushForce = forceStart:forceStep:forceEnd;
dataTable = pushSweep(K, tMax, pushForce, pushDuration, runTime, maxWorkers)

%% Variable Sweep (optional)
% Reruns MATLAB_Derivation.m for each value of one of its variables (any line "name = ...;") and finds the biggest push it survives
% Sweep within a sweep: list two names and put each one's values in a cell, like
% sweepName = ["phiDotMax" "c"];  sweepValues = {[.3 1 3 10 30], [25 75 225]};
runVariableSweep = true;
sweepName = ["phiDotMax" "phiMax"];
sweepValues = {[.03 .1 .3 1.0 3.0], [.001*pi .003*pi 0.01*pi 0.03*pi]};

if runVariableSweep
    [sweepTable, sweepRuns, forceGrid] = variableSweep(sweepName, sweepValues, tMax, pushForce, pushDuration, runTime, maxWorkers)
end
