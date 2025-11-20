function [lla, ptp] = StructTimeRead(varargin)
%STRUCTTIMEREAD interpolates a time point from Structure with time data.

% Copyright 1984-2006 The MathWorks, Inc.
% $Revision: 1.1.6.2 $ $Date: 2006/12/12 23:45:25 $

h = varargin{end};

if ~isstruct(h.TimeseriesSource)
    error('Aero:StructTimeRead:wrongType','TimeseriesSource must be a structure.');
end

if ~(isfield(h.TimeseriesSource,'time') && isfield(h.TimeseriesSource,'signals'))
    error('Aero:StructTimeRead:wrongFields','TimeseriesSource must contain time and signals fields.');
end

if (size(h.TimeseriesSource.signals,2) < 2)
    error('Aero:StructTimeRead:wrongDim','There must be at least two TimeseriesSource.signals.');
end

if ((size(h.TimeseriesSource.signals(1).values,2) < 3) || ...
    (size(h.TimeseriesSource.signals(2).values,2) < 3))
    error('Aero:StructTimeRead:wrongDimValues','TimeseriesSource.signals.values must be at least n-by-3.');
end

if (size(varargin,2) == 2)
    t   = varargin{1};
    lla = interp1(h.TimeseriesSource.time, h.TimeseriesSource.signals(1).values, t);
    ptp = interp1(h.TimeseriesSource.time, h.TimeseriesSource.signals(2).values, t);
else
    lla = h.TimeseriesSource.time(1);
    ptp = h.TimeseriesSource.time(end);
end

end
%[EOF] StructTimeRead.m
