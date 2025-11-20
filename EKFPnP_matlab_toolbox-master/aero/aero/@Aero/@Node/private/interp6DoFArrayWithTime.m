function [xyz, ptp] = interp6DoFArrayWithTime(varargin)
%INTERP6DOFARRAYWITHTIME interpolate 6-DoF array-with-time data
%
% Data layout: [Nx7] for N time samples
%
%   T,   X, Y, Z,  phi, theta, psi
%   T,   X, Y, Z,  phi, theta, psi
%

% Copyright 2007 The MathWorks, Inc.
% $Revision: 1.1.6.1 $ $Date: 2007/05/10 13:42:48 $

h = varargin{end};

if (size(h.TimeseriesSource,2) ~= 7)
    error('Aero:interp6DoFArrayWithTime:wrongDim','TimeseriesSource must be n-by-7.');
end

if (size(varargin,2) == 2)
    t = varargin{1};
    if isfinite(t)
        %--- interpolate vs. time
        xyz = interp1(h.TimeseriesSource(:,1), h.TimeseriesSource(:,2:4), t);
        ptp = interp1(h.TimeseriesSource(:,1), h.TimeseriesSource(:,5:7), t);
    else
        xyz = h.TimeseriesSource(1,1); % first time
        ptp = h.TimeseriesSource(end,1); % last time
    end
else
    %--- return initial data
    rowdat = h.TimeSeriesSource(1,:);
    xyz = rowdat(1,2:4);
    ptp = rowdat(1,5:7);
end

end

%[EOF] interp6DoFArrayWithTime.m
