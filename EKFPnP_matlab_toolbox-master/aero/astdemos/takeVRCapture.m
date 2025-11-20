function f = takeVRCapture(vrfigh)
% TAKEVRCAPTURE Takes a screen capture of a virtual reality window and
% places it in a figure. The figure is also adjusted to display
% appropriately. The input is the handle to the virtual reality figure
% (usually obtained by vrgcf).

% Copyright 2007 The MathWorks, Inc.
% $Revision: 1.1.6.2 $ $Date: 2007/11/22 16:37:57 $

% Create figure and get the background color of figure
f = figure; color = get(f,'color');

% Get current panel value for vrfigure
navPanelValue = get(vrfigh,'NavPanel');

% Turn off the navigation panel in vrfigure window. Pause statement lets
% the update finish before the vrfigure is captured in an image.
set(vrfigh,'NavPanel','none'); pause(1);

% Take snapshot of vrfigure window
vrwindowcapture = capture(vrfigh);

% Reset value to navigation panel
set(vrfigh,'NavPanel',navPanelValue);

% Put captured image into figure created above.
image(vrwindowcapture);

% Set axes color and size
set(gca,'XColor',color,'YColor',color,'TickDir','out','Position',[0 0 1 1]);