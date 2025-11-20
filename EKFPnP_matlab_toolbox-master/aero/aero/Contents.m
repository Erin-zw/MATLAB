% Aerospace Toolbox
% Version 2.2 (R2008b) 04-Aug-2008
%
% Axes Transformations.
%   angle2dcm         - Create direction cosine matrix from rotation angles.
%   angle2quat        - Convert rotation angles to quaternion.
%   dcm2alphabeta     - Convert direction cosine matrix to angle of attack 
%                       and sideslip angle.
%   dcm2angle         - Create rotation angles from direction cosine matrix.
%   dcm2latlon        - Convert direction cosine matrix to geodetic 
%                       latitude and longitude.
%   dcm2quat          - Convert direction cosine matrix to quaternion.
%   dcmbody2wind      - Convert angle of attack and sideslip angle to 
%                       direction cosine matrix.
%   dcmecef2ned       - Convert geodetic latitude and longitude to 
%                       direction cosine matrix.
%   ecef2lla          - Convert Earth-centered Earth-fixed (ECEF) 
%                       coordinates to geodetic coordinates.
%   geod2geoc         - Convert geodetic latitude to geocentric latitude.
%   geoc2geod         - Convert geocentric latitude to geodetic latitude.
%   lla2ecef          - Convert geodetic coordinates to Earth-centered 
%                       Earth-fixed (ECEF) coordinates.
%   quat2angle        - Convert quaternion to rotation angles.
%   quat2dcm          - Convert quaternion to direction cosine matrix.
%      
% Environment.
%   atmoscira         - Use COSPAR International Reference Atmosphere 1986.
%   atmoscoesa        - Use 1976 COESA atmosphere.
%   atmosisa          - Use International Standard Atmosphere Model.
%   atmoslapse        - Use Lapse Rate Atmosphere Model.
%   atmosnonstd       - Use climatic data from MIL-STD-210 or MIL-HDBK-310.
%   atmosnrlmsise00   - Use NRLMSISE-00 atmosphere model.
%   atmospalt         - Calculate pressure altitude based on ambient pressure.
%   geoidegm96        - Calculate the geoid height as determined from the
%                       EGM96 Geopotential Model.
%   gravitywgs84      - Implement the 1984 World Geodetic System (WGS84)
%                       representation of Earth's gravity.
%   wrldmagm          - Use World Magnetic Model.
%
% File Reading.
%   datcomimport      - Bring USAF Digital DATCOM file into MATLAB.
%
% Animation.
%   Aero.Animation                 - Construct animation object.
%   Aero.Body                      - Construct body object for use with 
%                                    animation object.
%   Aero.Camera                    - Construct camera object for use with 
%                                    animation object.
%   Aero.FlightGearAnimation       - Construct FlightGear animation object.
%   fganimation                    - Construct FlightGear animation object.
%   Aero.Geometry                  - Construct 3-D geometry for use with 
%                                    animation object.
%   Aero.Node                      - Construct node object for use with
%                                    virtual reality animation object.
%   Aero.Viewpoint                 - Construct viewpoint object for use with
%                                    virtual reality animation object.
%   Aero.VirtualRealityAnimation   - Construct virtual reality animation
%                                    object.
%
% Flight Parameters.
%   airspeed          - Compute airspeed from velocity.
%   alphabeta         - Compute incidence and sideslip angles.
%   correctairspeed   - Calculate equivalent airspeed (EAS), calibrated 
%                       airspeed (CAS) or true airspeed (TAS) from one of 
%                       the other two airspeeds.
%   dpressure         - Compute dynamic pressure using velocity and density.
%   geocradius        - Estimate radius of ellipsoid planet at geocentric 
%                       latitude.
%   machnumber        - Compute Mach number using velocity and speed of sound.
%   rrdelta           - Compute relative pressure ratio.
%   rrsigma           - Compute relative density ratio.
%   rrtheta           - Compute relative temperature ratio.
%
% Quaternion Math.
%   quatconj          - Calculate the conjugate of a quaternion.
%   quatdivide        - Divide a quaternion by another quaternion.
%   quatinv           - Calculate the inverse of a quaternion.
%   quatmod           - Calculate the modulus of a quaternion.
%   quatmultiply      - Calculate the product of two quaternions.
%   quatnorm          - Calculate the norm of a quaternion.
%   quatnormalize     - Normalize a quaternion.
%   quatrotate        - Rotate a vector by a quaternion.
%
% Time.
%   decyear           - Calculate decimal year.
%   juliandate        - Calculate Julian date.
%   leapyear          - Determine leap year.
%   mjuliandate       - Calculate modified Julian date.
%
% Unit Conversions.
%   convacc           - Convert from acceleration units to desired 
%                       acceleration units.
%   convang           - Convert from angle units to desired angle units.
%   convangacc        - Convert from angular acceleration units to desired 
%                       angular acceleration units.
%   convangvel        - Convert from angular velocity units to desired 
%                       angular velocity units.
%   convdensity       - Convert from density units to desired density units.
%   convforce         - Convert from force units to desired force units.
%   convlength        - Convert from length units to desired length units.
%   convmass          - Convert from mass units to desired mass units.
%   convpres          - Convert from pressure units to desired pressure units.
%   convtemp          - Convert from temperature units to desired 
%                       temperature units.
%   convvel           - Convert from velocity units to desired velocity units.

% Copyright 1990-2008 The MathWorks, Inc.
% Generated from Contents.m_template revision 1.1.6.8 $Date: 2008/03/28 15:20:39 $

