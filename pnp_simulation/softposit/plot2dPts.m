%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% 
% DISP2DPTS   Plot a set of 2D points in a figure.
%
%    plot2dPts(PNTPOS, LINESPEC, [OPTIONAL_ARGS]) plots the 2D points
%    in PNTPOS using the line specification LINESPEC.  PNTPOS is an Nx2
%    or a 2xN matrix of the X and Y coordinates of the points to plot.
%    (If N == 2, then each row of PNTPOS is assumed to be a different
%    2D point.)  LINESPEC is a character string of the type passed to
%    PLOT() that specifies the line color, marker type, and line type.
%    Most optional arguments are remembered from one call of this routine
%    to the next (and are associated with particular figure numbers), and
%    therefore don't need to be repeated from one call to the next.
%
%    Various optional arguments may also appear in any order:
%        'Title', TITLE      -- String giving title of the figure.
%        'Name', NAME        -- String giving name of the current data set.
%        'AdjMat', ADJMAT    -- NxN adjacency matrix for the data.
%        'FigNum', FIGNUM    -- Figure number. FIGNUM may be a single integer
%                               or may be [FN, NR, NC, POS]. In the later case,
%                               FN is the figure number, the figure has
%                               NRxNC axes, and POS is the position for
%                               the current plot.
%        'New'               -- Start a new figure?
%        'Overlay'           -- Overlay current points ontop of previous points?
%        'LineWidth', LWIDTH -- Line width.
%        'LabelPts'          -- Label the points?
%        'Axis', AXIS        -- AXIS may be a single number, the vector
%                               [XMIN XMAX YMIN YMAX], the string 'AUTO',
%                               or the string 'FREEZE'.  For the case
%                               of a single number, EACH axis displays
%                               the range -AXIS to +AXIS.  For the
%                               case of a vector, the axis are set to
%                               [XMIN XMAX YMIN YMAX].  When AXIS is
%                               'AUTO', the axis are automatically set.
%                               When AXIS is 'FREEZE', the axis are frozen
%                               after plotting the current data.
%
%    AUTHOR:
%        Philip David
%        Army Research Laboratory        University of Maryland
%        ATTN: AMSRL-CI-CB               Dept. of Computer Science
%        Adelphi, MD 20783               College Park, MD 20742
%
%    HISTORY:
%        14 July 2001 - P. David - Created.
%
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

function plot2dPts(pntpos, linespec, varargin)

persistent firstcall;
persistent fignum;
persistent figpos;
persistent numpntsets;
persistent pntnames;
persistent numlabeledsets;
persistent figtitle;
persistent fignrows;
persistent figncols;
persistent linewidth;
persistent axismode;           % 0 = No change, 1 = Auto, 2 = Manual
persistent axisxmin;
persistent axisxmax;
persistent axisymin;
persistent axisymax;
persistent showlegend;

% Initialize the default parameters.
if isempty(firstcall)
    firstcall = 0;
    fignum = 1;
    figpos = 1;
    for k = 1:100
        pntnames{k} = [];
        for j = 1:20
            numlabeledsets{k,j} = 0;
            numpntsets{k,j} = 0;
            showlegend{k,j} = 0;
        end
        figtitle{k} = [];
        fignrows{k} = 1;
        figncols{k} = 1;
        linewidth{k} = 1;
        axismode{k} = 1;
        axisxmin{k} = -500;
        axisxmax{k} = 500;
        axisymin{k} = -500;
        axisymax{k} = 500;
    end
end

% Make sure the data matrix PNTPOS is an Nx2 matrix.
[nrows, ncols] = size(pntpos);
if nrows == 0 & ncols == 0
    % We allow an empty set of points.
elseif nrows ~= 2 & ncols ~= 2
    error('PNTPOS must be Nx2 or 2xN');
elseif nrows == 2 & ncols == 2
    disp('plot2dPts: 2x2 point matrix, assuming each row is a 2D point.');
    pause;
elseif nrows == 2
    % Make the 2D point matrix is Nx2;
    pntpos = pntpos';
    tmp = ncols;
    ncols = nrows;
    nrows = ncols;
end

% Set default arguments.
curname = '';                  % Data set is not named.
pntadj = eye(nrows);           % No point is connected to any other.
newfig = 0;                    % Use previous figure number.
overlayfig = 0;                % Erase previous plot in this figure.
labelpts = 0;                  % Do not label the current set of points.

% Get optional arguments.
argnum = 1;
while argnum <= length(varargin)
    switch lower(varargin{argnum})
    case 'title'
        argnum = argnum + 1;
        figtitle{fignum} = varargin{argnum};
    case 'name'
        argnum = argnum + 1;
        curname = varargin{argnum};
    case 'adjmat'
        argnum = argnum + 1;
        pntadj = varargin{argnum};
    case 'fignum'
        argnum = argnum + 1;
        fignumdata = varargin{argnum};
        if length(fignumdata) == 1
            % Make a figure with one axis.
            fignum = fignumdata;
            fignrows{fignum} = 1;
            figncols{fignum} = 1;
            figpos = 1;
        elseif length(fignumdata) == 4
            % Make a figure with an MxN matrix of axes.
            fignum = fignumdata(1);
            fignrows{fignum} = fignumdata(2);
            figncols{fignum} = fignumdata(3);
            figpos = fignumdata(4);
        else
            error(['Invalid FIGNUM argument: ' mat2str(fignum)]);
        end
    case 'new'
        newfig = 1;
    case 'overlay'
        overlayfig = 1;
    case 'axis'
        argnum = argnum + 1;
        axisdata = varargin{argnum};
        if strcmpi(axisdata, 'AUTO')
            % Let the plot function pick a good axis.
            axismode{fignum} = 1;
        elseif strcmpi(axisdata, 'FREEZE')
            % Freeze the axis after plotting the current data.
            axismode{fignum} = 0;
        elseif length(axisdata) == 1
            % Display the same zero-centered range on both axes.
            axismode{fignum} = 2;
            axisxmin{fignum} = -axisdata;
            axisxmax{fignum} = axisdata;
            axisymin{fignum} = -axisdata;
            axisymax{fignum} = axisdata;
        elseif length(axisdata) == 4
            % Get the axis info from the vector [XMIN XMAX YMIN YMAX].
            axismode{fignum} = 2;
            axisxmin{fignum} = axisdata(1);
            axisxmax{fignum} = axisdata(2);
            axisymin{fignum} = axisdata(3);
            axisymax{fignum} = axisdata(4);
        else
            error(['Invalid AXIS argument: ' mat2str(axisdata)]);
        end
    case 'linewidth'
        argnum = argnum + 1;
        linewidth{fignum} = varargin{argnum};
    case 'labelpts'
        labelpts = 1;
    otherwise
        error(['Unknown argument label: ''' varargin{argnum} '''']);
    end
    argnum = argnum + 1;
end

figure(fignum);

% Start a new figure?
if newfig
    pntnames{fignum} = [];
    for j = 1:20
        numlabeledsets{fignum,j} = 0;
        numpntsets{fignum,j} = 0;
    end
    clf; 
end

if overlayfig & numpntsets{fignum,figpos} > 0
    % If there was a previous plot for this axis, then overlay the
    % current plot on top of it.
    numpntsets{fignum,figpos} = numpntsets{fignum,figpos} + 1;
    hold on;
else
    % Draw the first plot for this axis.
    pntnames{fignum,figpos} = [];
    numpntsets{fignum,figpos} = 1;
    numlabeledsets{fignum,figpos} = 0;
    showlegend{fignum,figpos} = 0;
    hold off;
end

subplot(fignrows{fignum}, figncols{fignum}, figpos);
set(fignum,'DoubleBuffer','on');

% Plot the data if there is any data to plot.
if nrows > 0, gplot(pntadj, pntpos, linespec); end

% Set the range of data to be displayed.
axis equal;
if axismode{fignum} == 1
    axis auto;
elseif axismode{fignum} == 2
    axis([axisxmin{fignum} axisxmax{fignum} axisymin{fignum} axisymax{fignum}]);
end

% Update the legend.
%     In the past, putting a legend on the image causes some of the
%     markers to disappear!  See below for the makeshift legend.
pntnames{fignum,figpos,numpntsets{fignum,figpos}} = curname;
if ~isempty(curname) | showlegend{fignum,figpos}
    showlegend{fignum,figpos} = 1;
    legend(pntnames{fignum,figpos,1:numpntsets{fignum,figpos}},'off');
end

% Tag the current data according to it's FIGNUM, FIGPOS, and PNTSETNUM
h = findobj('Type','Line','Color',linespec(1),'Tag','');
set(h,'Tag',mat2str([fignum figpos numpntsets{fignum,figpos}]));

% Set the size of all markers and lines that are the current color.
markersize = 8*ceil(linewidth{fignum});
set(h, 'MarkerSize', markersize);
set(h, 'LineWidth', ceil(linewidth{fignum}));

% Get the width and height of the plot.
axisrange = axis;                           % [xmin xmax ymin ymax]
width = axisrange(2) - axisrange(1);
height = axisrange(4) - axisrange(3);
set(gca,'units','points');
axsize = get(gca,'position');           % [left bottom width height] in points.
markratio = markersize./axsize(3:4);    % marker-size-to-axis-size ratio.

% Label the points.
if labelpts
    switch mod(numlabeledsets{fignum,figpos},4)
    case 0
        % halign = 'left'; valign = 'top';
        % dx = 1; dy = -1;
        halign = 'left'; valign = 'middle';
        dx = 1; dy = 0;
    case 1
        % halign = 'right'; valign = 'bottom';
        % dx = -1; dy = 1;
        halign = 'right'; valign = 'middle';
        dx = -1; dy = 0;
    case 2
        % halign = 'right'; valign = 'top';
        % dx = -1; dy = -1;
        halign = 'center'; valign = 'top';
        dx = 0; dy = -1;
    case 3
        % halign = 'left'; valign = 'bottom';
        % dx = 1; dy = -1;
        halign = 'center'; valign = 'bottom';
        dx = 0; dy = 1;
    end
    dx = 0.5*dx*markratio(1)*width;
    dy = 0; % 0.4*dy*markratio(2)*height;
    for k = 1:nrows
        h = text(pntpos(k,1)+dx, pntpos(k,2)+dy, int2str(k), ...
                 'VerticalAlignment', valign, 'HorizontalAlignment', halign, ...
                 'FontSize', 10, 'Color', linespec(1));
    end
    numlabeledsets{fignum,figpos} = numlabeledsets{fignum,figpos} + 1;
end

% Create a makeshift legend until the regular legend works.
% if ~isempty(curname)
%     text(axisrange(1)+0.05*width, ...
%          axisrange(4)-(numpntsets{fignum,figpos})*0.05*height, ...
%          curname, 'FontSize', 10, 'Color', linespec(1));
% end

% Display a figure title.
if ~isempty(figtitle{fignum})
    title(figtitle{fignum});
end

drawnow;

if axismode{fignum} == 0
    % Freeze the axis at their current settings.
    axisxmin{fignum} = axisrange(1);
    axisxmax{fignum} = axisrange(2);
    axisymin{fignum} = axisrange(3);
    axisymax{fignum} = axisrange(4);
    axismode{fignum} = 2;
end

return;