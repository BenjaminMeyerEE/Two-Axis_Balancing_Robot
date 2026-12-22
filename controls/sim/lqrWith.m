function K = lqrWith(name, value)
% Runs the LQR part of MATLAB_Derivation.m (everything above "%% Run Sim") with one of its
% variables set to a different value, and returns the gain
name = char(name);
code = fileread(which('MATLAB_Derivation.m'));
stop = strfind(code, '%% Run Sim');
code = code(1:stop(1)-1);

line = ['^[ \t]*' name '[ \t]*=[^;\n]*;'];
if ~isvarname(name) || isempty(regexp(code, line, 'once', 'lineanchors'))
    error('The LQR part of MATLAB_Derivation.m has no line "%s = ...;"', name);
end
code = regexprep(code, line, [name ' = ' mat2str(value, 17) ';'], 'once', 'lineanchors');

K = [];
evalc(code);
end
