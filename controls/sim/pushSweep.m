function dataTable = pushSweep(K, torqueLimit, pushForce, pushDuration, runTime, stopAtFail)
% Pushes the robot once for each force in pushForce and records how it responds
if nargin < 6, stopAtFail = false; end
pushForce = pushForce(:);
numRuns = numel(pushForce);
[maxPitch, pitchOvershoot, maxDistance, distanceOvershoot, maxRoll, rollOvershoot, clipTime] = deal(nan(numRuns, 1));
result = strings(numRuns, 1);

for run = 1:numRuns
    in = Simulink.SimulationInput('robot_balance');
    in = setModelParameter(in, 'StopTime', num2str(runTime));
    in = setVariable(in, 'K', K);
    in = setVariable(in, 'push_force', pushForce(run), 'Workspace', 'robot_balance');
    in = setVariable(in, 'push_duration', pushDuration, 'Workspace', 'robot_balance');
    out = sim(in);

    pitch = out.logsout.get('pitch_deg').Values;
    roll = out.logsout.get('roll_deg').Values;
    distance = out.logsout.get('distance').Values;
    torque = out.logsout.get('torque').Values;

    maxPitch(run) = max(abs(pitch.Data));
    maxRoll(run) = max(abs(roll.Data));
    maxDistance(run) = max(abs(distance.Data));
    clipTime(run) = sum(diff(torque.Time) .* (abs(torque.Data(1:end-1)) >= 0.999*torqueLimit));

    % Pass = ran the full time. The model stops early if the frame touches the ground
    if out.tout(end) >= runTime - 1e-6
        result(run) = "Pass";
        pitchOvershoot(run) = overshootOf(pitch.Data);
        distanceOvershoot(run) = overshootOf(distance.Data);
        rollOvershoot(run) = overshootOf(roll.Data);
    else
        result(run) = "Fail";
        if stopAtFail, break, end
    end
end

impulse = pushForce * pushDuration;   % N*s
dataTable = table(impulse, pushForce, maxPitch, pitchOvershoot, maxDistance, distanceOvershoot, maxRoll, rollOvershoot, clipTime, result, ...
    'VariableNames', ["Impulse (N*s)", "Push Force (N)", "Pitch Angle", "Pitch Overshoot", "Max Distance Away", "Distance Overshoot", ...
    "Roll Angle", "Roll Overshoot", "Time Torque Clipped", "Pass/Fail"]);
dataTable = dataTable(result ~= "", :);
end

function overshoot = overshootOf(data)
% How far the signal goes past where it ends up, after its biggest swing
[~, biggest] = max(abs(data));
wayBack = sign(data(biggest)) * data(biggest:end);
overshoot = wayBack(end) - min(wayBack);
end
