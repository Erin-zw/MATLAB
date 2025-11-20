function [xyz, ptp] = CustomReadBodyTSData(varargin)
% CUSTOMREADBODYTSDATA read function for custom source type with the
% format:
% 
%    data.time
%    data.X
%    data.Y
%    data.Z
%    data.phi
%    data.theta
%    data.psi
%
% Copyright 1984-2006 The MathWorks, Inc.
% $Revision: 1.1.6.1 $ $Date: 2006/12/12 23:45:47 $ Standard Mathworks

h = varargin{end};

if (size(varargin,2) == 2)
    t   = varargin{1};

    if isfinite(varargin{1})
        
        xyz(1) = interp1(h.TimeseriesSource.time, h.TimeseriesSource.X, t);
        xyz(2) = interp1(h.TimeseriesSource.time, h.TimeseriesSource.Y, t);
        xyz(3) = interp1(h.TimeseriesSource.time, h.TimeseriesSource.Z, t);

        ptp(1) = interp1(h.TimeseriesSource.time, h.TimeseriesSource.phi, t);
        ptp(2) = interp1(h.TimeseriesSource.time, h.TimeseriesSource.theta, t);
        ptp(3) = interp1(h.TimeseriesSource.time, h.TimeseriesSource.psi, t);
    else
        xyz = h.TimeseriesSource.time(1); % first time
        ptp = h.TimeseriesSource.time(end); % last time
    end
else
    %--- return initial data
    xyz = [h.TimeSeriesSource.X(1),...
           h.TimeSeriesSource.Y(1),...
           h.TimeSeriesSource.Z(1)];

    ptp = [h.TimeSeriesSource.phi(1),...
           h.TimeSeriesSource.theta(1),...
           h.TimeSeriesSource.psi(1)];
end


