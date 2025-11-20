function sigma = rrsigma( rho, mach, gamma )
%  RRSIGMA Compute relative density ratio.
%   S  = RRSIGMA( RHO, MACH, G ) computes M density relative ratios,
%   S, from M static densities, RHO, M Mach numbers, MACH and M specific
%   heat ratios, G.  RHO must be in kilograms per meter cubed.
%
%   Limitations: 
%
%   For cases in which total density ratio is desired (Mach number is
%   nonzero), the total density is calculated assuming perfect gas (with
%   constant molecular weight, constant pressure specific heat, and
%   constant specific heat ratio) and dry air.  
% 
%   Examples:
%
%   Determine relative density ratio for three densities:
%      sigma = rrsigma( [ 1.225  0.3639  0.0953 ], 0.5, 1.4 )
%
%   Determine relative density ratio for three densities at
%   different conditons: 
%      sigma = rrsigma( [ 1.225  0.3639  0.0953 ], 0.5, [1.4 1.35 1.4])
%
%   Determine relative density ratio for three densities at three
%   different conditions:
%      sigma = rrsigma( [ 1.225  0.3639  0.0953 ], [ 0.5 1 2], [1.4 1.35 1.4])
%
%   See also RRDELTA, RRTHETA.

%   Copyright 2000-2007 The MathWorks, Inc.
%   $Revision: 1.1.6.3 $  $Date: 2008/01/10 21:06:42 $

%   Reference: 
%   [1] Aeronautical Vestpocket Handbook, United Technologies Pratt &
%   Whitney, August, 1986.

if ~isnumeric( rho )
    error('aero:rrsigma:notnumeric1', ...
        'Density input was not a numeric value.');
end

if ~isnumeric( mach )
    error('aero:rrsigma:notnumeric2', ...
        'Mach number input was not a numeric value.');
end

if ~isnumeric( gamma )
    error('aero:rrsigma:notnumeric3', ...
        'Specific heat ratio input was not a numeric value.');
end
    
try
    sigma = ( rho./1.225 ).*( 1 + 0.5.*(gamma - 1).*mach.^2 ).^(1./(gamma - 1));
catch wrongdim
    newExc = MException('aero:rrsigma:wrongdim', ...
                   'Gamma, mach and density inputs do not match in size.');
    newExc = newExc.addCause(wrongdim);
    throw(newExc);
end
