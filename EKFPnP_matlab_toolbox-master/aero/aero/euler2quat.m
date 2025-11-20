function q = euler2quat( angles )
% EULER2QUAT Obsolete conversion for Euler angles to quaternion.
%   EULER2QUAT is obsolete and may be removed from future versions. Please
%   use ANGLE2QUAT instead. 
%
%   See also ANGLE2QUAT.

%  EULER2QUAT Convert Euler angles to quaternion.
%   Q = EULER2QUAT( EA ) calculates the quaternion, Q, for given Euler
%   angles, EA.   Input EA is a M-by-3 matrix of Euler angles.  Q returns
%   an M-by-4 matrix containing M quaternions. Q has its scalar number as
%   the first column.  Euler angles are input in radians. 
%
%   Examples:
%
%   Determine the quaternion from ea = [0.7854 0 0.7854]:
%      q = euler2quat([0.7854 0 0.7854])
%
%   Determine the quaternions from multiple Euler angles:
%      ea = [0.7854 0 0.7854; 0.5 0.3 0.1];
%      q = euler2quat(ea)
%
%   See also DCM2QUAT, QUAT2DCM, QUAT2ANGLE, ANGLE2QUAT.

%   Copyright 2000-2007 The MathWorks, Inc.
%   $Revision: 1.1.6.2 $  $Date: 2007/05/10 13:42:34 $

warning('aero:euler2quat:ObsoleteFunction', 'EULER2QUAT function is obsolete. Use the ANGLE2QUAT command instead.');

if any(~isreal(angles) || ~isnumeric(angles))
    error('aero:euler2quat:isnotreal','Input elements are not real numbers.');
end

if (size(angles,2) ~= 3)
    error('aero:euler2quat:wrongdim','Input dimension is not M-by-3.');
end

cang = cos( angles/2 );
sang = sin( angles/2 );

q = [ cang(:,1).*cang(:,2).*cang(:,3) + sang(:,1).*sang(:,2).*sang(:,3), ...
       sang(:,1).*cang(:,2).*cang(:,3) - cang(:,1).*sang(:,2).*sang(:,3), ... 
       cang(:,1).*sang(:,2).*cang(:,3) + sang(:,1).*cang(:,2).*sang(:,3), ...
       cang(:,1).*cang(:,2).*sang(:,3) - sang(:,1).*sang(:,2).*cang(:,3)];
