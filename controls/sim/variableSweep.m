function [sweepTable, allRuns] = variableSweep(name, values, torqueLimit, pushForce, pushDuration, runTime)
% Redesigns the LQR for each value of one variable and finds the biggest push it survives.
% sweepTable has the last passing push for each value, allRuns has every push that was run.
sweepTable = table();
allRuns = table();

for i = 1:numel(values)
    K = lqrWith(name, values(i));
    runs = pushSweep(K, torqueLimit, pushForce, pushDuration, runTime, true);

    value = table(values(i), 'VariableNames', string(name));
    allRuns = [allRuns; repmat(value, height(runs), 1), runs]; %#ok<AGROW>

    lastPass = find(runs.("Pass/Fail") == "Pass", 1, 'last');
    best = runs(1, 1:end-1);
    if isempty(lastPass)
        best{1, :} = NaN;
    else
        best = runs(lastPass, 1:end-1);
    end
    sweepTable = [sweepTable; value, best]; %#ok<AGROW>
    fprintf('%s = %g: passed up to %g N\n', name, values(i), best{1, 2});
end

sweepTable.Properties.VariableNames(2:3) = ["Max Impulse Passed (N*s)", "Max Force Passed (N)"];
end
