function as = airspeed( vel )
%  AIRSPEED Compute airspeed from velocity.
%   AS = AIRSPEED( V ) computes M airspeeds, AS, from an M-by-3 array of
%   velocities, V.   
%
%   Examples:
%
%   Determine airspeed for velocity in feet per second:
%      as = airspeed( [84.3905  33.7562  10.1269] )
%
%   Determine airspeed for velocity in knots:
%      as = airspeed( [ 50 20 6; 5 0.5 2])
%
%   See also ALPHABETA, CORRECTAIRSPEED, DPRESSURE, MACHNUMBER. 

%   Copyright 2000-2005 The MathWorks, Inc.
%   $Revision: 1.1.6.1 $  $Date: 2005/11/01 23:38:48 $

if ~isnumeric( vel )
    error('aero:airspeed:notnumeric', ...
        'Velocity input was not a numeric value.');
end

if (size(vel,2)==3)
    as = sqrt(vel(:,1).^2 + vel(:,2).^2 + vel(:,3).^2);
else
    error('aero:airspeed:wrongdim',...
        'Velocity array is not M-by-3.');
end
