function mach = machnumber( vel, a )
%  MACHNUMBER Compute Mach number using velocity and speed of sound.
%   MACH = MACHNUMBER( V, A ) computes M Mach numbers, MACH, from an M-by-3
%   array of velocities, V and a array of M speeds of sound, A.  V and A
%   must have the same velocity units.  
%
%   Examples:
%
%   Determine mach number for velocity and speed of sound in feet per
%   second:
%      mach = machnumber( [84.3905  33.7562  10.1269], 1116.4505 )
%
%   Determine mach number for velocity and speed of sound in meters per
%   second:
%      mach = machnumber( [25.7222 10.2889 3.0867], [ 340.2941  295.0696 ])
%
%   Determine mach number for velocity and speed of sound in knots:
%      mach = machnumber( [ 50 20 6; 5 0.5 2], [ 661.4789  573.5694])
%
%   See also AIRSPEED, ALPHABETA, DPRESSURE.

%   Copyright 2000-2005 The MathWorks, Inc.
%   $Revision: 1.1.6.1 $  $Date: 2005/11/01 23:39:16 $

if ~isnumeric( vel )
    error('aero:machnumber:notnumeric1', ...
        'Velocity input was not a numeric value.');
end

if ~isnumeric( a )
    error('aero:machnumber:notnumeric2', ...
        'Speed of sound input was not a numeric value.');
end

if (size(vel,2)~=3)
    error('aero:machnumber:wrongdim',...
        'Velocity array is not M-by-3.');
end

if ( size(vel,1)==size(a,2) )
    a = a';
elseif  ~( isscalar(a) || (size(vel,1)==size(a,1)) )
    error('aero:machnumber:wrongdim', ...
        'Speed of sound input was not a scalar or an array of M.');
end

mach = airspeed(vel)./a;
