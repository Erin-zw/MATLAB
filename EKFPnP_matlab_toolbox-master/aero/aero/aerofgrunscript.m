function aerofgrunscript( OutputFileName, FlightGearBaseDirectory, GeometryModelName, ...
                          DestinationPort, AirportId, RunwayId, InitialAltitude, ...
                          InitialHeading, OffsetDistance, OffsetAzimuth, varargin )
% AEROFGRUNSCRIPT internal function containing common code for generating run 
% script for Flight Gear Flight Simulator.

% Copyright 1984-2007 The MathWorks, Inc.
% $Revision: 1.1.6.4 $ $Date: 2007/09/18 02:02:04 $

error(nargchk(10, 11, nargin,'struct'));

% determine which computer type for which the run script should be generated

% currently recognizing {'auto', 'pcwin', 'glnx86', 'mac', 'maci', 'maci64', 'hpux', 'sol64'}
% others may need to be edited.
comptype = 'auto';

if nargin == 11
    if ischar(varargin{1})
        comptype = lower(varargin{1});
    else
        error('aero:aerofgrunscript:nonComputerString','Computer type must be string.');
    end
end

if strcmp(comptype,'auto')
    % generate run script for current computer
    comptype = lower(computer);
end

%--- Set output file

if strncmp(comptype,'pc',2)
    sep = '\\';
else  % isunix
    sep = '/';
end

%--- FGFS is on: win32, alpha, arm, hppa, i386, ia64, m68k, mips, mipsel, powerpc, s390, sparc

switch comptype
    case 'pcwin'
        cputype = 'win32';
    case 'glnx86'
        cputype = 'i386';
    case 'mac'
        cputype = 'mac';
    case 'maci'
        cputype = 'mac';
    case 'maci64'
        cputype = 'mac';
    case 'hpux'
        cputype = 'hppa';
    case 'sol64'
        cputype = 'sparc';
    otherwise
        cputype = 'EDIT_THIS_NAME';
        aeroFGArchNotFoundMsgFmt = 'Generated batch file "%s" needs hand editing to work';
        warning('aero:aerofgrunscript:ArchNotFound', ...
            aeroFGArchNotFoundMsgFmt, ...
            OutputFileName );
end

if ispc
    if (FlightGearBaseDirectory(2) == ':')
        % if the base directory has a DOS drive letter, then

        % it is necessary to ensure we are "logged" onto that
        % drive before doing a cd operation
        fmt = [ FlightGearBaseDirectory(1:2), '\n'];
        fmt = [fmt, 'cd %s\n\n' ];
    end
elseif ismac 
    fmt = '#! /bin/csh \n\n'; % run file as shell script on mac
    fmt = [fmt, 'cd %s%sFlightGear.app%sContents%sResources \n\n'];
else
    fmt = '#! /bin/csh \n\n'; % run file as shell script on unix
    fmt = [fmt, 'cd %s\n\n' ];
end

% set FG_ROOT based on platform
if ispc
    fmt = [fmt, 'SET FG_ROOT=%s%sdata\n' ];
elseif ismac
    fmt = fmt; %#ok<ASGSL> % no environment setup on the mac 
else
    fmt = [fmt, '#setenv LD_LIBRARY_PATH %s%slib:$LD_LIBRARY_PATH\n' ];
    fmt = [fmt, '#setenv FG_ROOT %s%sdata\n' ];
    fmt = [fmt, '#setenv FG_SCENERY %s%sScenery:$FG_ROOT%sScenery:$FG_ROOT%sWorldScenery\n\n' ];
end

% set executable location based on platform 
if ispc
    fmt = [fmt, '.%sbin%s%s%sfgfs'];
elseif ismac
    fmt = [fmt, '.%sfgfs --fg-root=.%s '];
else
    fmt = [fmt, 'fgfs'];
end
fmt = [fmt, ' --aircraft=%s --fdm=network,localhost,5501,%s,5503 --fog-fastest --disable-clouds --start-date-lat=2004:06:01:09:00:00 --disable-sound --in-air --enable-freeze --airport-id=%s --runway=%s --altitude=%g --heading=%g --offset-distance=%g --offset-azimuth=%g\n'];

% Add '+' to write over old file instead of appending
fh = fopen(OutputFileName,'wt+');

if ispc
    fprintf( fh, fmt, ...
             FlightGearBaseDirectory, ...
             FlightGearBaseDirectory, ...
             sep, sep, sep, cputype, sep, ...
             GeometryModelName, ...
             DestinationPort, ...
             AirportId, ...
             RunwayId, ...
             InitialAltitude, ...
             InitialHeading, ...
             OffsetDistance, ...
             OffsetAzimuth );
elseif ismac
    fprintf( fh, fmt, ...
             FlightGearBaseDirectory, sep, sep, sep, ...
             sep, sep, ...
             GeometryModelName, ...
             DestinationPort, ...
             AirportId, ...
             RunwayId, ...
             InitialAltitude, ...
             InitialHeading, ...
             OffsetDistance, ...
             OffsetAzimuth );
    
else 
    fprintf( fh, fmt, ...
             FlightGearBaseDirectory, ...
             FlightGearBaseDirectory, sep, ...
             FlightGearBaseDirectory, sep, ...
             FlightGearBaseDirectory, sep, sep, sep, ...
             GeometryModelName, ...
             DestinationPort, ...
             AirportId, ...
             RunwayId, ...
             InitialAltitude, ...
             InitialHeading, ...
             OffsetDistance, ...
             OffsetAzimuth );
end
fclose(fh);

% make unix/mac script runnable
if ~ispc
    system(['chmod 755 ' OutputFileName]);
end

%--- Now that file is output anyway, check if base dir exists and
%    give a warning if it doesn't exist

if ~exist(FlightGearBaseDirectory,'dir')
    aeroFGDirNotFoundMsg = 'The FlightGear base directory was not found at "%s" on this computer';
    warning('aero:aerofgrunscript:FGDirNotFound', ...
        aeroFGDirNotFoundMsg, ...
        FlightGearBaseDirectory);
end
