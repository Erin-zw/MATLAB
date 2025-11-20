function [lon_wrapped, lon] = wraplongitude( lon, inputUnits, maxRange )
% WRAPLONGITUDE internal function to check and fix angle wrapping in
% longitude.

%   Copyright 2007 The MathWorks, Inc.
%   $Revision: 1.1.6.1 $  $Date: 2007/04/25 03:01:39 $

% Convert units if necessary
if strcmp(inputUnits,'deg')
    lon = convang(lon,'deg','rad');
end

lon_wrapped = false;

switch maxRange
    % Range goes between -pi and pi
    case {'180','pi'}
        idx = lon > pi | lon < -pi;
        if any(idx)
            lon(idx) = mod(lon(idx),pi*(-sign(lon(idx))));
            lon_wrapped = true;
        end
    % Range goes between 0 and 2*pi
    case {'360','2*pi'}
        idx = lon > 2*pi | lon < 0;
        if any(idx)
            lon(idx) = mod(lon(idx),2*pi);
            lon_wrapped = true;
        end
    otherwise
        % do nothing
end

% Convert units if necessary
if strcmp(inputUnits,'deg')
    lon = convang(lon,'rad','deg');
end