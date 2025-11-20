function th = rrtheta( temp, mach, gamma )
%  RRTHETA Compute relative temperature ratio.
%   TH  = RRTHETA( T0, MACH, G ) computes M temperature relative ratios,
%   TH, from M static temperatures, T0, M Mach numbers, MACH and M specific
%   heat ratios, G.  T0 must be in kelvin.
%
%   Limitations: 
%
%   For cases in which total temperature ratio is desired (Mach number is
%   nonzero), the total temperature is calculated assuming perfect gas
%   (with constant molecular weight, constant pressure specific heat, and
%   constant specific heat ratio) and dry air. 
%
%   Examples:
%
%   Determine relative temperature ratio for three temperatures:
%      th = rrtheta( [ 273.15  310.9278  373.15 ], 0.5, 1.4 )
%
%   Determine relative temperature ratio for three temperatures at
%   different conditons: 
%      th = rrtheta( [ 273.15  310.9278  373.15 ], 0.5, [1.4 1.35 1.4])
%
%   Determine relative temperature ratio for three temperature at three
%   different conditions:
%      th = rrtheta( [ 273.15  310.9278  373.15 ], [ 0.5 1 2], [1.4 1.35 1.4])
%
%   See also RRDELTA, RRSIGMA.
%

%   Copyright 2000-2007 The MathWorks, Inc.
%   $Revision: 1.1.6.3 $  $Date: 2008/01/10 21:06:43 $
 
%   Reference: 
%   [1] Aeronautical Vestpocket Handbook, United Technologies Pratt &
%   Whitney, August, 1986.

if ~isnumeric( temp )
    error('aero:rrtheta:notnumeric1', ...
        'Temperature input was not a numeric value.');
end

if ~isnumeric( mach )
    error('aero:rrtheta:notnumeric2', ...
        'Mach number input was not a numeric value.');
end

if ~isnumeric( gamma )
    error('aero:rrtheta:notnumeric3', ...
        'Specific heat ratio input was not a numeric value.');
end

try
    th = ( 1 + 0.5.*(gamma - 1).*mach.^2 ).*( temp./288.15 );
catch wrongdim
    newExc = MException('aero:rrtheta:wrongdim', ...
               'Gamma, mach and temperature inputs do not match in size.');
    newExc = newExc.addCause(wrongdim);
    throw(newExc);
end
