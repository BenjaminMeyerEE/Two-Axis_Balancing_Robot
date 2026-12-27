function [sweepTable, allRuns, forceGrid] = variableSweep(name, values, torqueLimit, pushForce, pushDuration, runTime, maxWorkers)
% Reruns MATLAB_Derivation.m for each value of one of its variables and finds the biggest push the robot survives.
% For a sweep within a sweep, name is a list of variables and values is a cell with the values for each. Every combination is run.
% Everything the script makes (K, alpha, ...) goes to the model, so any variable in it can be swept.
% sweepTable has the last passing push for each combination, allRuns has every push that was run.
% forceGrid is the biggest force passed with the first variable down the side and the second across the top
if nargin < 7, maxWorkers = 4; end
name = string(name);
if ~iscell(values), values = {values}; end

combos = combinations(values{:});
combos.Properties.VariableNames = name;
numDesigns = height(combos);

for i = numDesigns:-1:1
    [~, designs(i)] = lqrWith(name, combos{i, :});
end
runs = pushSweep(designs, torqueLimit, pushForce, pushDuration, runTime, maxWorkers);
if ~iscell(runs), runs = {runs}; end

sweepTable = table();
allRuns = table();
for i = 1:numDesigns
    value = combos(i, :);
    allRuns = [allRuns; repmat(value, height(runs{i}), 1), runs{i}]; %#ok<AGROW>

    % Last pass before the first push it does not survive
    lastPass = find(runs{i}.("Pass/Fail") ~= "Pass", 1) - 1;
    if isempty(lastPass), lastPass = height(runs{i}); end
    best = runs{i}(1, 1:end-1);
    if lastPass == 0
        best{1, :} = NaN;
    else
        best = runs{i}(lastPass, 1:end-1);
    end
    sweepTable = [sweepTable; value, best]; %#ok<AGROW>
end
sweepTable.Properties.VariableNames(numel(name) + (1:2)) = ["Max Impulse Passed (N*s)", "Max Force Passed (N)"];

forceGrid = table();
if numel(name) == 2
    passed = reshape(sweepTable.("Max Force Passed (N)"), numel(values{2}), numel(values{1}))';
    forceGrid = array2table(passed, 'RowNames', name(1) + " = " + values{1}(:), 'VariableNames', name(2) + " = " + values{2}(:));
end
end
