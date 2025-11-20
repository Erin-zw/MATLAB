function [trans, rot] = interpStructWithTime(varargin)
%INTERPSTRUCTWITHTIME interpolate structure-with-time data
%
% Data layout: Simulink structure with time for N time samples
%
%   data.time is a N-by-1 array
%   data.signals(1).values is a N-by-3 array of X, Y, Z
%   data.signals(2).values is a N-by-3 array of phi, theta, psi
% 

% Copyright 2007 The MathWorks, Inc.
% $Revision: 1.1.6.1 $ $Date: 2007/05/10 13:42:49 $

h = varargin{end};

% TODO change these checks to be correct for vr data.
if ~isstruct(h.TimeseriesSource)
    error('Aero:interpStructWithTime:wrongType','TimeseriesSource must be a structure.');
end

if ~(isfield(h.TimeseriesSource,'time') && isfield(h.TimeseriesSource,'signals'))
    error('Aero:interpStructWithTime:wrongFields','TimeseriesSource must contain time and signals fields.');
end

if (size(h.TimeseriesSource.signals,2) < 2)
    error('Aero:interpStructWithTime:wrongDim','There must be at least two TimeseriesSource.signals.');
end

if ((size(h.TimeseriesSource.signals(1).values,2) < 3) || ...
    (size(h.TimeseriesSource.signals(2).values,2) < 3))
    error('Aero:interpStructWithTime:wrongDimValues','TimeseriesSource.signals.values must be at least n-by-3.');
end

if (size(varargin,2) == 2)
    t = varargin{1};
    if isfinite(t)
        %--- interpolate vs. time
        trans = interp1(h.TimeseriesSource.time, h.TimeseriesSource.signals(1).values, t);
        rot = interp1(h.TimeseriesSource.time, h.TimeseriesSource.signals(2).values, t);
    else
        trans = h.TimeseriesSource.time(1); % first time
        rot = h.TimeseriesSource.time(end); % last time
    end
else
    %--- return initial data
   trans = h.TimeseriesSource.signals(1).values(1,1:3);
   rot = h.TimeseriesSource.signals(2).values(1,1:3);
end

end

%[EOF] interpStructWithTime.m
