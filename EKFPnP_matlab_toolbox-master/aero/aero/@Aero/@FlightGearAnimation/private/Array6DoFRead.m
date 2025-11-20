function [lla, ptp] = Array6DoFRead(varargin)
%ARRAY6DOFREAD interpolates a time point from an N-by-7 array containing
%time data.

% Copyright 1984-2006 The MathWorks, Inc.
% $Revision: 1.1.6.2 $ $Date: 2006/12/12 23:45:24 $

h = varargin{end};

if (size(h.TimeseriesSource,2) ~= 7)
    error('Aero:Array6DoFRead:wrongDim','TimeseriesSource must be n-by-7.');
end

% columns for 6-DoF data: TIME LAT LON ALT PHI THETA PSI
if (size(varargin,2) == 2)
    t   = varargin{1};
    lla = interp1(h.TimeseriesSource(:,1), h.TimeseriesSource(:,2:4), t);
    ptp = interp1(h.TimeseriesSource(:,1), h.TimeseriesSource(:,5:7), t);
else
    lla = h.TimeseriesSource(1,1);
    ptp = h.TimeseriesSource(end,1);
end

end
%[EOF] Array6DoFRead.m
