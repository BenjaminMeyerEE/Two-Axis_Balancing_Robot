function [K, vars] = lqrWith(name, value)
% Runs MATLAB_Derivation.m with some of its variables set to different values.
% name and value can be lists, to change more than one variable at once.
% Returns the gain, and every number the script made (vars), for passing to the model.
name = string(name);
code = fileread(which('MATLAB_Derivation.m'));

for i = 1:numel(name)
    line = ['^[ \t]*' char(name(i)) '[ \t]*=[^;\n]*;'];
    if ~isvarname(name(i)) || isempty(regexp(code, line, 'once', 'lineanchors'))
        error('MATLAB_Derivation.m has no line "%s = ...;"', name(i));
    end
    code = regexprep(code, line, [char(name(i)) ' = ' mat2str(value(i), 17) ';'], 'once', 'lineanchors');
end

[K, vars] = runScript(code);
end

function [K, vars] = runScript(code__)
K = [];
evalc(code__);
vars = struct();
for n__ = who'
    v__ = eval(n__{1});
    if (isnumeric(v__) || islogical(v__)) && ~strcmp(n__{1}, 'code__')
        vars.(n__{1}) = v__;
    end
end
end
