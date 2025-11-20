function dcm = dcmecef2ned( lat, lon )
%  DCMECEF2NED Convert geodetic latitude and longitude to direction cosine matrix.
%   N = DCMECEF2NED( LAT, LON ) calculates the direction cosine matrix, N,
%   for given set of geodetic latitude and longitude, LAT, LON.   LAT is an M array of
%   geodetic latitudes.  LON is an M array of longitudes.  N returns an 3-by-3-by-M
%   matrix containing M direction cosine matrices.  N performs the
%   coordinate transformation of a vector in Earth-centered Earth-fixed
%   (ECEF) axes into a vector in north-east-down (NED) axes.  Geodetic
%   latitudes and longitudes are input in degrees.  
%
%   Examples:
%
%   Determine the direction cosine matrix from geodetic latitude and longitude:
%      lat = 45; 
%      lon = -122;
%      dcm = dcmecef2ned( lat, lon )
%
%   Determine the direction cosine matrix from multiple geodetic latitude and longitude:
%      lat = [45 37.5]; 
%      lon = [-122 -85];
%      dcm = dcmecef2ned( lat, lon )
%
%   See also ANGLE2DCM, DCM2ANGLE, DCM2LATLON.


%   Copyright 2000-2005 The MathWorks, Inc.
%   $Revision: 1.1.6.2 $  $Date: 2006/09/27 00:15:55 $

if any(~isreal(lat) || ~isnumeric(lat))
    error('aero:dcmecef2ned:isnotreal1','Latitude input is not a real number.');
end

if any(~isreal(lon) || ~isnumeric(lon))
    error('aero:dcmecef2ned:isnotreal2','Longitude input is not a real number.');
end

if (length(lat) ~= length(lon))
    error('aero:dcmecef2ned:wrongdim','Inputs are not all arrays of M.');
end

if (abs(lat)>90)
    error('aero:dcmecef2ned:exceed90','Latitude input is greater than +/-90 degrees.');
end

if (abs(lon)>180)
    error('aero:dcmecef2ned:exceed180','Longitude input is greater than +/-180 degrees.');
end

angles = convang( [lat(:) lon(:)] ,'deg','rad');

dcm = zeros(3,3,size(angles,1));
cang = cos( angles );
sang = sin( angles );

dcm(1,1,:) = -cang(:,2).*sang(:,1);
dcm(1,2,:) = -sang(:,2).*sang(:,1);
dcm(1,3,:) = cang(:,1);
dcm(2,1,:) = -sang(:,2);
dcm(2,2,:) = cang(:,2);
dcm(2,3,:) = 0.0;
dcm(3,1,:) = -cang(:,2).*cang(:,1);
dcm(3,2,:) = -sang(:,2).*cang(:,1);
dcm(3,3,:) = -sang(:,1);
