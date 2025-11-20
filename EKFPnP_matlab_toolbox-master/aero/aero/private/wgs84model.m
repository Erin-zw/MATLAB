function [f R] = wgs84model
%  WGS84MODEL is an internal function which returns flattening and
%  equatorial radius of the WGS84 ellipsoid model
%
%   See also WORLDPARAMS. 

%   Copyright 2000-2005 The MathWorks, Inc.
%   $Revision: 1.1.6.1 $  $Date: 2005/11/01 23:39:25 $

% This is a placeholder until there is a function available in
% toolbox/shared that contains additional ellipsoid models

% flattening
f  = 1/298.257223563;

% equatorial radius
R =  6378137;

