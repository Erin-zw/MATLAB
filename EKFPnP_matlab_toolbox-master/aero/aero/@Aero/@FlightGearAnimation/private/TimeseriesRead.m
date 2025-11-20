function [lla, ptp] = TimeseriesRead(varargin)
%TIMESERIESREAD interpolates a time point from Timeseries

% Copyright 1984-2006 The MathWorks, Inc.
% $Revision: 1.1.6.2 $ $Date: 2006/12/12 23:45:26 $

h = varargin{end};

if ~isa(h.TimeseriesSource,'timeseries')
    error('Aero:TimeseriesRead:wrongType','TimeseriesSource must be a time series.');
end

if (size(h.TimeseriesSource.data,2)< 6)
    error('Aero:TimeseriesRead:wrongDim','TimeseriesSource must be at least n-by-6.');
end

if (size(varargin,2) == 2)
    t   = varargin{1};
    lla = interp1( h.TimeseriesSource.Time, h.TimeseriesSource.Data(:,1:3), t );    
    ptp = interp1( h.TimeseriesSource.Time, h.TimeseriesSource.Data(:,4:6), t );
else
    lla = h.TimeseriesSource.TimeInfo.Start;
    ptp = h.TimeseriesSource.TimeInfo.End;
end

end
%[EOF] TimeseriesRead.m

