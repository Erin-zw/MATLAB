function h = Body(varargin)
%Body Create a body object for use with an animation
%
% The normal use sequence is:
%   <create>
%   <configure/customize>
%   load
%   generatePatches (requires an axes from a figure)
%   <set timeseries data source>
%   move / update
%
% By default, an Aero.Body natively uses aircraft XYZ coordinates
% for the body geometry and the timeseries data. Convert timeseries
% data from other coordinate systems on the fly by registering a 
% different CoordTransformFcn.
%
% See also: Aero.Geometry

% Copyright 2006 The MathWorks, Inc.
% $Revision: 1.1.6.1 $ $Date: 2006/09/27 00:16:16 $

h = Aero.Body;
h.Geometry = Aero.Geometry;

end

%[EOF] Body.m
