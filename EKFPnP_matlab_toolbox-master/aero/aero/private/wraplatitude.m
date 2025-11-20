function [lat_wrapped, lat, lon] = wraplatitude( lat, lon, units)
% WRAPLATITUDE internal function to check and fix angle wrapping in
% latitude and longitude if needed.

%   Copyright 2007 The MathWorks, Inc.
%   $Revision: 1.1.6.1 $  $Date: 2007/04/25 03:01:38 $

% Convert units if necessary
if strcmp(units,'deg')
    lat = convang(lat,'deg','rad');
    lon = convang(lon,'deg','rad');
end

% Set lat_wrapped flag to false
lat_wrapped = false;

% Determine if any latitudes need to be wrapped
idx = lat > pi/2 | lat < -pi/2;

if any(idx)

    % Determine quadrant
    qd = ceil(mod(lat(idx),2*pi)/(pi/2));

    % Based on quadrant, these are the appropriate terms to use
    t = [0 pi/2 0 -pi/2;1 -1 -1 1];

    % Calculate latitude
    lat(idx) = t(1,qd) + t(2,qd).*mod(mod(lat(idx),2*pi),pi/2);
    lon(idx) = lon(idx) + pi;

    % Set lat_wrapped flag to true if necessary
    lat_wrapped = true;
    
end

% Convert units if necessary
if strcmp(units,'deg')
    lat = convang(lat,'rad','deg');
    lon = convang(lon,'rad','deg');
end