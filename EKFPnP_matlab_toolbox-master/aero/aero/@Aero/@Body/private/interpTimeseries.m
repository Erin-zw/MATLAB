function [xyz, ptp] = interpTimeseries(varargin)
%INTERPTIMESERIES interpolate timeseries data
%
% Data layout: 
%
%   MATLAB time series object using data [ X, Y, Z,  phi, theta, psi ] and time
%   for N time samples. 
%
% See Also: TIMESERIES

% Copyright 2006 The MathWorks, Inc.
% $Revision: 1.1.6.2 $ $Date: 2006/12/12 23:45:12 $

h = varargin{end};

if ~isa(h.TimeseriesSource,'timeseries')
    error('Aero:interpTimeseries:wrongType','TimeseriesSource must be a time series.');
end

if (size(h.TimeseriesSource.data,2)< 6)
    error('Aero:interpTimeseries:wrongDim','TimeseriesSource must be at least n-by-6.');
end

if (size(varargin,2) == 2)
    t = varargin{1};
    if isfinite(t)
        %--- interpolate vs. time
        xyz = interp1(h.TimeseriesSource.Time, h.TimeseriesSource.Data(:,1:3), t);
        ptp = interp1(h.TimeseriesSource.Time, h.TimeseriesSource.Data(:,4:6), t);
    else
        xyz = h.TimeseriesSource.TimeInfo.Start; % first time
        ptp = h.TimeseriesSource.TimeInfo.End; % last time
    end
else
    %--- return initial data
    xyz = h.TimeseriesSource.Data(1,1:3);
    ptp = h.TimeseriesSource.Data(1,4:6);
end

end

%[EOF] interpTimeSeries.m
