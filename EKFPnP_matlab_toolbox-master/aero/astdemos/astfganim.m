%% Displaying Flight Trajectory Data
% Visualize flight trajectories with a FlightGear Animation object.
%
% *Note:* When running this demo within the product, you will need to
% customize the demo with your FlightGear installation and uncomment the
% GenerateRunScript, system and play commands. You will need to copy the
% $MATLAB/toolbox/aero/astdemos/HL20 directory into the
% $FLIGHTGEAR/data/Aircraft/ directory.  
%
% Copyright 1990-2008 The MathWorks, Inc.
% $Revision: 1.1.6.5 $ $Date: 2008/02/20 00:59:57 $
%

%% Load Recorded Flight Trajectory Data
%
% The flight trajectory data for this example was stored in a comma
% separated value formatted file.  Using *csvread*, the data is read from 
% the file starting at row 1 and column 0 skipping the header information.

tdata = csvread('asthl20log.csv',1,0);

%% Create a Time Series Object from Trajectory Data
%
% The time series object, ts, is created from the latitude, longitude,
% altitude, and Euler angle data along with the time array in tdata using
% the MATLAB(R) *timeseries* command.  Latitude, longitude, and Euler angles are
% also converted from degrees to radians using the *convang* function. 

ts = timeseries([convang(tdata(:,[3 2]),'deg','rad') ...
                 tdata(:,4) convang(tdata(:,5:7),'deg','rad')],tdata(:,1));

%%
% Other options for imported data that are easily created from this data
% are 'Array6DoF', 
%
% ts = [tdata(:,1) convang(tdata(:,[3 2]),'deg','rad') tdata(:,4) ...
%                                        convang(tdata(:,5:7),'deg','rad')];
%
% and 'Array3DoF'.
%
% ts = [tdata(:,1) convang(tdata(:,3),'deg','rad') tdata(:,4) ...
%                                         convang(tdata(:,6),'deg','rad')];

%% Use FlightGearAnimation Object to Play Back Trajectory Data

%%
% Open a FlightGearAnimation object.
%%
h = Aero.FlightGearAnimation;

%%
% Set FlightGearAnimation object properties for timeseries.
%%

h.TimeseriesSourceType = 'Timeseries';
h.TimeseriesSource = ts;

%%
% Set FlightGearAnimation object properties regarding FlightGear
%%
% These properties include the path to the installation directory, the
% version number, the aircraft geometry model, and network information for
% FlightGear flight simulator. 

h.FlightGearBaseDirectory = 'C:\Program Files\FlightGear10';
h.FlightGearVersion = '1.0';
h.GeometryModelName = 'HL20';
h.DestinationIpAddress = '127.0.0.1';
h.DestinationPort = '5502';

%%
% Set the desired initial conditions (location and orientation) for
% FlightGear flight simulator.  

h.AirportId = 'KSFO';
h.RunwayId = '10L';
h.InitialAltitude = 7224;
h.InitialHeading = 113;
h.OffsetDistance = 4.72;
h.OffsetAzimuth = 0;

%%
% Set the seconds of animation data per second of wall-clock time.
h.TimeScaling = 5;

%%
% Use get(h) to check the FlightGearAnimation object properties and their
% values.

get(h)

%% Create a Run Script for Launching FlightGear Flight Simulator
%%
% To start FlightGear with the desired initial conditions (location, date,
% time, weather, and operating modes), it is best to create a run script by
% using the *GenerateRunScript* command.  By default, *GenerateRunScript*
% saves the run script as a text file named 'runfg.bat'.

%%
% GenerateRunScript(h)

%%
% This file does not need to be generated each time the data is viewed, but
% only when the desired initial conditions or FlightGear information
% changes.

%% Start FlightGear Flight Simulator
%% 
% To start FlightGear from the MATLAB command prompt, the *system* command
% can be used to execute the run script created by *GenerateRunScript*.

%%
% system('runfg.bat &');

%%
% *Tip:* With the FlightGear window in focus, press the V key to alternate
% between the different aircraft views: cockpit view, helicopter view, and
% chase view. 

%% Play Back the Flight Trajectory
%%
% Once FlightGear is up and running, the FlightGearAnimation object can
% start to communicate with FlightGear.  To animate FlightGear with the
% flight trajectory data use the *play* command.
%%
% play(h)

%%
% <<../figures/astfganim01.png>>

displayEndOfDemoMessage(mfilename)