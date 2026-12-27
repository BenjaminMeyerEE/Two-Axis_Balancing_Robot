function dataTable = pushSweep(K, torqueLimit, pushForce, pushDuration, runTime, maxWorkers)
% Pushes the robot once for each force in pushForce and records how it responds. The runs go through parsim.
% K is the gain, or a struct of script variables (from lqrWith) that all go to the model.
% K can also be a struct array with one design in each element. Then dataTable is a cell with one table for each design
if nargin < 6, maxWorkers = 4; end
pushForce = pushForce(:);
numRuns = numel(pushForce);
if isstruct(K), designs = K(:); else, designs = struct('K', K); end
numDesigns = numel(designs);
names = fieldnames(designs);

folder = pwd;
in(1:numDesigns, 1:numRuns) = Simulink.SimulationInput('robot_balance');
for d = 1:numDesigns
    for run = 1:numRuns
        in(d, run) = setModelParameter(in(d, run), 'StopTime', num2str(runTime));
        in(d, run) = setPreSimFcn(in(d, run), @(x) runIn(x, folder));
        for k = 1:numel(names)
            in(d, run) = setVariable(in(d, run), names{k}, designs(d).(names{k}));
        end
        in(d, run) = setVariable(in(d, run), 'push_force', pushForce(run), 'Workspace', 'robot_balance');
        in(d, run) = setVariable(in(d, run), 'push_duration', pushDuration, 'Workspace', 'robot_balance');
    end
end

startPool(maxWorkers);
out = parsim(in(:), 'ShowProgress', 'on');
out = reshape(out, numDesigns, numRuns);

dataTable = cell(numDesigns, 1);
for d = 1:numDesigns
    if isfield(designs, 'tMax'), torqueLimit = designs(d).tMax; end
    dataTable{d} = runTable(out(d, :), torqueLimit, pushForce, pushDuration, runTime);
end
if numDesigns == 1, dataTable = dataTable{1}; end
end

function in = runIn(in, folder)
% The model finds its geometry files from the current folder, and parsim runs the workers somewhere else
cd(folder);
end

function startPool(maxWorkers)
% Opens a pool of at most maxWorkers. Without Parallel Computing Toolbox parsim runs one at a time
if isempty(which('parpool')), return, end
pool = gcp('nocreate');
if isempty(pool) || pool.NumWorkers > maxWorkers
    delete(pool);
    cluster = parcluster('Processes');
    parpool(cluster, min(maxWorkers, cluster.NumWorkers));
end
end

function dataTable = runTable(out, torqueLimit, pushForce, pushDuration, runTime)
numRuns = numel(pushForce);
[maxPitch, pitchOvershoot, maxDistance, distanceOvershoot, maxRoll, rollOvershoot, clipTime] = deal(nan(numRuns, 1));
result = strings(numRuns, 1);

for run = 1:numRuns
    if ~isempty(out(run).ErrorMessage)
        warning('The %g N run did not finish: %s', pushForce(run), out(run).ErrorMessage);
        result(run) = "Error";
        continue
    end

    pitch = out(run).logsout.get('pitch_deg').Values;
    roll = out(run).logsout.get('roll_deg').Values;
    distance = out(run).logsout.get('distance').Values;
    torque = out(run).logsout.get('torque').Values;

    maxPitch(run) = max(abs(pitch.Data));
    maxRoll(run) = max(abs(roll.Data));
    maxDistance(run) = max(abs(distance.Data));
    clipTime(run) = sum(diff(torque.Time) .* (abs(torque.Data(1:end-1)) >= 0.999*torqueLimit));

    % Pass = ran the full time. The model stops early if the frame touches the ground
    if out(run).tout(end) >= runTime - 1e-6
        result(run) = "Pass";
        pitchOvershoot(run) = overshootOf(pitch.Data);
        distanceOvershoot(run) = overshootOf(distance.Data);
        rollOvershoot(run) = overshootOf(roll.Data);
    else
        result(run) = "Fail";
    end
end

impulse = pushForce * pushDuration;   % N*s
dataTable = table(impulse, pushForce, maxPitch, pitchOvershoot, maxDistance, distanceOvershoot, maxRoll, rollOvershoot, clipTime, result, ...
    'VariableNames', ["Impulse (N*s)", "Push Force (N)", "Pitch Angle", "Pitch Overshoot", "Max Distance Away", "Distance Overshoot", ...
    "Roll Angle", "Roll Overshoot", "Time Torque Clipped", "Pass/Fail"]);
end

function overshoot = overshootOf(data)
% How far the signal goes past where it ends up, after its biggest swing
[~, biggest] = max(abs(data));
wayBack = sign(data(biggest)) * data(biggest:end);
overshoot = wayBack(end) - min(wayBack);
end
