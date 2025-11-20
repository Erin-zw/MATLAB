function p = lla2ecef( lla, varargin )
%  LLA2ECEF Convert geodetic coordinates to Earth-centered Earth-fixed
%  (ECEF)  coordinates.
%   P = LLA2ECEF( LLA ) converts an M-by-3 array of geodetic coordinates
%   (latitude, longitude and altitude), LLA, to an M-by-3 array of ECEF
%   coordinates, P.  LLA is in [degrees degrees meters].  P is in meters.
%   The default ellipsoid planet is WGS84. 
%
%   P = LLA2ECEF( LLA, MODEL ) is an alternate method for converting
%   the coordinates, for a specific ellipsoid planet.  Currently only 'WGS84' is
%   supported for MODEL.
%
%   P = LLA2ECEF( LLA, F, RE ) is another alternate method for
%   converting the coordinates for a custom ellipsoid planet defined by
%   flattening, F, and the equatorial radius, RE in meters. 
%
%   Examples:
%
%   Determine ECEF coordinates at a latitude, longitude and altitude: 
%      p = lla2ecef( [ 0 45 1000 ] )
%
%   Determine ECEF coordinates at multiple latitude, longitude and altitude
%   specifying WGS84 ellipsoid model:
%      p = lla2ecef( [  0 45 1000; 45 90 2000 ], 'WGS84' )
%
%   Determine ECEF coordinates at multiple latitude, longitude and altitude
%   specifying custom ellipsoid model:
%      f = 1/196.877360;
%      Re = 3397000;
%      p = lla2ecef( [  0 45 1000; 45 90 2000 ],  f, Re )
%
%   See also ECEF2LLA, GEOC2GEOD, GEOD2GEOC.

%   Copyright 2000-2005 The MathWorks, Inc.
%   $Revision: 1.1.6.1 $  $Date: 2005/11/01 23:39:15 $

error(nargchk(1, 3, nargin,'struct'));

if ~isnumeric( lla )
    error('aero:lla2ecef:notnumeric', ...
        'Position input was not a numeric value.');
end

if (size( lla, 2) ~= 3)
    error('aero:lla2ecef:wrongdim','Position input dimension is not M-by-3.');
end

[f R] = worldparams(nargin, varargin);

[x y z] = geodetic2ecef(convang(lla(:,1), 'deg','rad'), ...
                                  convang(lla(:,2), 'deg','rad'), ...
                                  lla(:,3), [R sqrt( 1 - ( 1 - f )^2 )]);

p = [x y z];