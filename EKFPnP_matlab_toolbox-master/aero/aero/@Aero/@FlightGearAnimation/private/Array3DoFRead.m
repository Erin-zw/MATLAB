function [lla, ptp] = Array3DoFRead(varargin)
%ARRAY3DOFREAD interpolates a time point from an N-by-4 array containing
%time data.

% Copyright 1984-2006 The MathWorks, Inc.
% $Revision: 1.1.6.2 $ $Date: 2006/12/12 23:45:23 $

h = varargin{end};

if (size(h.TimeseriesSource,2) ~= 4)
    error('Aero:Array3DoFRead:wrongDim','TimeseriesSource must be n-by-4.');
end

% columns for 3-DoF data: TIME LAT ALT THETA
if (size(varargin,2) == 2)
    t   = varargin{1};
    lla = interp1(h.TimeseriesSource(:,1), h.TimeseriesSource(:,2:3), t);
    lla = [lla(1) 0 lla(2)];
    ptp = interp1(h.TimeseriesSource(:,1), h.TimeseriesSource(:,4), t);
    ptp = [0 ptp 0];
else
    lla = h.TimeseriesSource(1,1);
    ptp = h.TimeseriesSource(end,1);
end

end
%[EOF] Array3DoFRead.m
