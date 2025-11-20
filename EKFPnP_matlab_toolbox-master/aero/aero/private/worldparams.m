function [f R] = worldparams(narg, varg)
% WORLDPARAMS internal function returning flattening and equatorial radius
% of planets. 
%
%   See also ECEF2LLA, GEOC2GEOD, GEOD2GEOC, GEOCRADIUS, LLA2ECEF, WGS84MODEL. 

%   Copyright 2000-2005 The MathWorks, Inc.
%   $Revision: 1.1.6.1 $  $Date: 2005/11/01 23:39:26 $

if (narg == 1)
    % use WGS84 model
    [f R] = wgs84model;
end

if (narg == 2) 
    if ~ischar(varg{1})
        error('aero:worldparams:notchar','World model type is not a string');
    end
    % get world model type - only WGS84 supported for now
    type = varg{1};
    switch lower( type )
        case 'wgs84'
            [f R] = wgs84model;
        otherwise
            error('aero:worldparams:invalidmodel', ...
                'Unknown world model, %s', type);
    end
end

if (narg == 3) 
    if (~isnumeric(varg{1}) || ~isscalar(varg{1}))
        error('aero:worldparams:notnumeric2', ...
            'Flattening input was not a numeric scalar value.');
    end
    if (~isnumeric(varg{2}) || ~isscalar(varg{2}))
        error('aero:worldparams:notnumeric3', ...
            'Radius input was not a numeric scalar value.');
    end
    f = varg{1};
    R = varg{2};
end