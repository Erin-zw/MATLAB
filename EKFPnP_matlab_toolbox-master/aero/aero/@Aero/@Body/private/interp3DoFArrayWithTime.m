function [xyz, ptp] = interp3DoFArrayWithTime(varargin)
%INTERP3DOFARRAYWITHTIME interpolate 3-DoF array-with-time data
%
% Data layout: [Nx4] for N time samples
%
%   T,   X, Z,  theta
%   T,   X, Z,  theta
%

% Copyright 2006 The MathWorks, Inc.
% $Revision: 1.1.6.2 $ $Date: 2006/12/12 23:45:09 $

h = varargin{end};

if (size(h.TimeseriesSource,2) ~= 4)
    error('Aero:interp3DoFArrayWithTime:wrongDim','TimeseriesSource must be n-by-4.');
end

if (size(varargin,2) == 2)
    t = varargin{1};
    if isfinite(t)
        %--- interpolate vs. time
        xyz = interp1(h.TimeseriesSource(:,1), h.TimeseriesSource(:,2:3), t);
        xyz = [xyz(1) 0 xyz(2)];
        ptp = interp1(h.TimeseriesSource(:,1), h.TimeseriesSource(:,4), t);
        ptp = [0 ptp 0];
    else
        xyz = h.TimeseriesSource(1,1); % first time
        ptp = h.TimeseriesSource(end,1); % last time
    end
else
    %--- return initial data
    rowdat = h.TimeSeriesSource(1,:);
    xyz = [rowdat(1,2) 0 rowdat(1,3)];
    ptp = [0 rowdat(1,4) 0];
end

end

%[EOF] interp3DoFArrayWithTime.m
