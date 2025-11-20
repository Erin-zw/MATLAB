function h = atmospalt( P, varargin )
%  ATMOSPALT Calculate pressure altitude based on ambient pressure.
%   H = ATMOSPALT(P, ACTION) computes the pressure altitude based on
%   ambient pressure. Pressure altitude is the altitude with specified
%   ambient pressure in the 1976 Committee on the Extension of the Standard
%   Atmosphere (COESA) United States standard. Pressure altitude is also
%   known as the mean sea level (MSL) altitude. 
%
%   Inputs for ATMOSPALT is:
%   P      :an array of M ambient pressures in pascal.
%   ACTION :a string to determine action for out of range input. Specify if
%          out of range input invokes a 'Warning', 'Error', or no action
%          ('None'). The default is 'Warning'.
%
%   Outputs calculated for the COESA model are: 
%   H      :an array of M pressure altitudes or MSL altitudes in meters. 
%
%   Limitation: 
%
%   Below the pressure of 0.3961 Pa (approximately 0.00006 psi) and above
%   the pressure of 101325 Pa (approximately 14.7 psi), altitude values are
%   extrapolated logarithmically. Air is assumed to be dry and an ideal gas.
%
%   Examples:
%
%   Calculate the pressure altitude at a static pressure of 101325 pascals
%   with warnings for out of range inputs: 
%      h = atmospalt(101325)
%
%   Calculate the pressure altitude at a static pressure of 101325 and
%   26436 pascals with errors for out of range inputs: 
%      h = atmospalt([101325 26436], 'Error' )
%
%   See also ATMOSCIRA, ATMOSCOESA

%   Copyright 2000-2007 The MathWorks, Inc.
%   $Revision: 1.1.6.2 $  $Date: 2007/03/05 15:42:02 $

%   Reference:  U.S. Standard Atmosphere, 1976, U.S. Government Printing 
%   Office, Washington, D.C.

error(nargchk(1, 2, nargin,'struct'));

if ~isnumeric( P )
    % Altitude should be a numeric array.  Otherwise error.
    error('aero:atmospalt:notnumeric', ...
        'The pressure altitude input must be a numeric value.');
end

action = 'warning';

if nargin > 1
    if ~ischar( varargin{1} )
        error('aero:atmospalt:inputtype',...
            'Action input must be a string.');
    end
    if any(strcmpi({'error' 'warning' 'none'},varargin{1}))
        action = lower( varargin{1} );
    else
        error('aero:atmospalt:unknownstring',...
                ['Action string, %s, is not recognized. Action '...
                 'string must be either ''none'', ''warning'', or '...
                 '''error''.'],varargin{1});
    end
end

% Handle action for pressure altitude checking
handleaction();

h = paltmethod( P );

%=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-
    function handleaction()
        switch action
            case 'none'
                % no checking of pressure
            case 'warning'
                if (any( P(:) < 0.3961 ) || any( P(:) > 101325 ))
                    warning('aero:atmospalt:toolow', ['A pressure is outside the ' ...
                        'range of 0.3961 Pa to 101325 Pa.  Output values will '...
                        'be extrapolated for those pressures.']);
                end
            case 'error'
                if (any( P(:) < 0.3961 ) || any( P(:) > 101325 ))
                    error('aero:atmospalt:toolow', ['A pressure is  outside the ' ...
                        'range of 0.3961 Pa to 101325 Pa.']);
                end
            otherwise
        end
    end
%=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-
end