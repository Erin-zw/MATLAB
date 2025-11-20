function [ lat lon ] = dcm2latlon( dcm ) 
%  DCM2LATLON Convert direction cosine matrix to geodetic latitude and longitude.
%   [LAT LON] = DCM2LATLON( N ) calculates the geodetic latitude and
%   longitude, LAT, LON, for given direction cosine matrix, N.   N is a
%   3-by-3-by-M matrix containing M orthogonal direction cosine matrices.
%   LAT is an M array of geodetic latitude.  LON is an M array of
%   longitudes.  N performs the coordinate transformation of a vector in
%   Earth-centered Earth-fixed (ECEF) axes into a vector in north-east-down
%   (NED) axes.  Geodetic latitudes and longitudes are output in degrees. 
%
%   Examples:
%
%   Determine the geodetic latitude and longitude from direction cosine matrix:
%      dcm = [ 0.3747    0.5997    0.7071; ...
%              0.8480   -0.5299         0; ...
%              0.3747    0.5997   -0.7071]; 
%      [lat lon] = dcm2latlon( dcm )
%
%   Determine the geodetic latitude and longitude from multiple direction cosine matrices:
%      dcm =        [ 0.3747    0.5997    0.7071; ...
%                     0.8480   -0.5299         0; ...
%                     0.3747    0.5997   -0.7071]; 
%      dcm(:,:,2) = [-0.0531    0.6064    0.7934; ...
%                     0.9962    0.0872         0; ...
%                    -0.0691    0.7903   -0.6088]; 
%      [lat lon] = dcm2latlon( dcm )
%
%   See also ANGLE2DCM, DCM2ANGLE, DCMECEF2NED.


%   Copyright 2000-2005 The MathWorks, Inc.
%   $Revision: 1.1.6.2 $  $Date: 2006/09/27 00:15:52 $

if any(~isreal(dcm) || ~isnumeric(dcm))
    error('aero:dcm2latlon:isnotreal', 'Input elements are not real numbers.');
end

if ((size(dcm,1) ~= 3) || (size(dcm,2) ~= 3))
    error('aero:dcm2latlon:wrongdim','Input dimension is not 3-by-3-by-M.');
end

lat = convang( asin(-dcm(3,3,:)),'rad','deg');
lon = convang( atan2(-dcm(2,1,:), dcm(2,2,:)),'rad','deg');

lat = lat(:);
lon = lon(:);
