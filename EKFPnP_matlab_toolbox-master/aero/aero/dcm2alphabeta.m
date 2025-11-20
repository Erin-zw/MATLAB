function [ alpha beta ] = dcm2alphabeta( dcm ) 
%  DCM2ALPHABETA Convert direction cosine matrix to angle of attack and sideslip angle.
%   [ A, B ] = DCM2ALPHABETA( N ) calculates the angle of attack and
%   sideslip angle, A, B, for given direction cosine matrix, N.   N is a
%   3-by-3-by-M matrix containing M orthogonal direction cosine matrices.
%   A is an M array of angles of attack.  B is an M array of sideslip
%   angles.  N performs the coordinate transformation of a vector in
%   body-axes into a vector in wind-axes.  Angles of attack and sideslip
%   angles are output in radians. 
%
%   Examples:
%
%   Determine the angle of attack and sideslip angle from direction cosine matrix:
%      dcm = [ 0.8926    0.1736    0.4162; ...
%             -0.1574    0.9848   -0.0734; ...
%             -0.4226         0    0.9063]; 
%      [ alpha beta ] = dcm2alphabeta( dcm )
%
%   Determine the angle of attack and sideslip angle from multiple direction cosine matrices:
%      dcm =        [ 0.8926    0.1736    0.4162; ...
%                    -0.1574    0.9848   -0.0734; ...
%                    -0.4226         0    0.9063]; 
%      dcm(:,:,2) = [ 0.9811    0.0872    0.1730; ...
%                    -0.0859    0.9962   -0.0151; ...
%                    -0.1736         0    0.9848]; 
%      [ alpha beta ] = dcm2alphabeta( dcm )
%
%   See also ANGLE2DCM, DCM2ANGLE, DCMBODY2WIND.


%   Copyright 2000-2005 The MathWorks, Inc.
%   $Revision: 1.1.6.2 $  $Date: 2006/09/27 00:15:50 $

if any(~isreal(dcm) || ~isnumeric(dcm))
    error('aero:dcm2alphabeta:isnotreal', 'Input elements are not real numbers.');
end

if ((size(dcm,1) ~= 3) || (size(dcm,2) ~= 3))
    error('aero:dcm2alphabeta:wrongdim','Input dimension is not 3-by-3-by-M.');
end

beta = asin(dcm(1,2,:));
alpha = asin(-dcm(3,1,:));

beta = beta(:);
alpha = alpha(:);
