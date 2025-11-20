%% Visualize Aircraft Takeoff via the Virtual Reality Toolbox(TM)
% Visualize aircraft takeoff and chase helicopter with the virtual reality
% animation object. This demo illustrates how you can use the
% Aero.VirtualRealityAnimation object to set up a virtual reality animation
% based on the asttkoff.wrl file. The scene simulates an aircraft takeoff.
% The demo adds a chase vehicle to the simulation and a chase viewpoint
% associated with the new vehicle.
%
% Copyright 2007 The MathWorks, Inc.

%% Create the Animation Object
% This code creates an instance of the |Aero.VirtualRealityAnimation|
% object. See
% |<matlab:web([docroot,'/toolbox/aerotbx/ug/virtualrealityanimationaero.virtualrealityanimation.html']) Aero.VirtualRealityAnimation>|
% for more information.
h = Aero.VirtualRealityAnimation;

%% Set the Animation Object Properties

%%
% This code sets the number of frames per second and the seconds of
% animation data per second time scaling. |'FramesPerSecond'| controls the
% rate at which frames are displayed in the figure window. |'TimeScaling'|
% is the seconds of animation data per second time scaling.
%
% The |'TimeScaling'| and |'FramesPerSecond'| properties determine the time
% step of the simulation. The settings in this demo result in a time step
% of approximately 0.5s. The equation is:
%
% (1/FramesPerSecond)*TimeScaling + extra terms to handle for sub-second precision.
h.FramesPerSecond = 10;
h.TimeScaling = 5;

%%
% This code sets the .wrl file to be used in the virtual reality animation.
h.VRWorldFilename = [matlabroot,'/toolbox/aero/astdemos/asttkoff.wrl'];

%% Change Directory
% The VirtualRealityAnimation object methods use temporary .wrl files to
% keep track of changes to the world. This requires the directory
% containing the original .wrl file to be writable. This code runs the demo
% from a temporary directory to ensure there are no issues with directory
% permissions. Note if you are running a demo copy of the 
% Virtual Reality Toolbox(TM) you will receive an error.

% Copy file to temporary directory
copyfile(h.VRWorldFilename,[tempdir,'asttkoff.wrl'],'f');
% Set world filename to the copied .wrl file.
h.VRWorldFilename = [tempdir,'asttkoff.wrl'];

%% Initialize the Virtual Reality Animation Object
% The |<matlab:web([docroot,'/toolbox/aerotbx/ug/initializeaero.virtualrealityanimation.html']) initialize>| 
% method loads the animation world described in the |'VRWorldFilename'|
% field of the animation object. When parsing the world, node objects are
% created for existing nodes with DEF names. The |initialize| method also
% opens the Virtual Reality Toolbox Viewer.
h.initialize();

%% Initial Scene
% To view the initial scene:
h1 = takeVRCapture(h.VRFigure);

%% Set Additional Node Information
% This code sets simulation timeseries data. |takeoffData.mat| contains
% logged simulated data. |takeoffData| is set up as a
% |'StructureWithTime'|, which is one of the default data formats.
load takeoffData
h.Nodes{7}.TimeseriesSource = takeoffData;
h.Nodes{7}.TimeseriesSourceType = 'StructureWithTime';

%% Set Coordinate Transform Function
% The virtual reality animation object expects positions and rotations in
% aerospace body coordinates. If the input data is different, you must
% create a coordinate transformation function in order to correctly line up
% the position and rotation data with the surrounding objects in the
% virtual world. This code sets the coordinate transformation function for
% the virtual reality animation. 
%
% In this particular case, if the input translation coordinates are
% [x1,y1,z1], they must be adjusted as follows: [X,Y,Z] = -[y1,x1,z1]. The
% custom transform function can be seen here:
% |<matlab:edit([matlabroot,'/toolbox/aero/astdemos/vranimCustomTransform.m']) matlabroot/toolbox/aero/astdemos/vranimCustomTransform.m>|
h.Nodes{7}.CoordTransformFcn = @vranimCustomTransform;

%% Add a Chase Helicopter
% This code shows how to add a chase helicopter to the animation object.
%%
% You can view all the nodes currently in the virtual reality animation
% object by using the
% |<matlab:web([docroot,'/toolbox/aerotbx/ug/nodeinfoaero.virtualrealityanimation.html']) nodeInfo>|
% method. When called with no output argument, this method prints the node
% information to the command window. With an output argument, the method sets node
% information to that argument.
h.nodeInfo;

%%
% Use the |<matlab:web([docroot,'/toolbox/aerotbx/ug/addnodeaero.virtualrealityanimation.html']) addNode>|
% method to add another node to the object. By default, each time you add or remove a node or route, or when you call the
% |<matlab:web([docroot,'/toolbox/aerotbx/ug/saveasaero.virtualrealityanimation.html']) saveas>|
% method, Aerospace Toolbox displays a message about the current .wrl file
% location. To disable this message, set the |'ShowSaveWarning'| property
% in the VirtualRealityAnimation object.
h.ShowSaveWarning = false;
h.addNode('Lynx',[matlabroot,'/toolbox/aero/astdemos/chaseHelicopter.wrl']);

%%
% This code moves the camera angle of the virtual reality figure to view
% the aircraft and newly added helicopter. Another call to |nodeInfo| shows
% the newly added Node objects.
set(h.VRFigure,'CameraDirection',[0.45 0 -1]);
h.nodeInfo
%%
% Adjust newly added helicopter to sit on runway.
setfield(h.Node{2}.VRNode,'translation',[0 1.5 0]); %#ok<SFLD,STFLD>

%% Scene With Chase Helicopter Added
% To view the scene with the chase helicopter:
h2 = takeVRCapture(h.VRFigure);

%%
% This code sets data properties for the chase helicopter. The
% |'TimeseriesSourceType'| is the default |'Array6DoF'|, so no additional
% property changes are needed. The same coordinate transform function
% (|vranimCustomTransform|) is used for this node as the preceding node.
% The previous call to |nodeInfo| returned the node index (2).
load chaseData
h.Nodes{2}.TimeseriesSource = chaseData;
h.Nodes{2}.CoordTransformFcn = @vranimCustomTransform;

%% Play Animation
% The |<matlab:web([docroot,'/toolbox/aerotbx/ug/playaero.virtualrealityanimation.html']) play>|
% method runs the simulation for the specified timeseries data.
h.play();

%% Create New Viewpoint
% This code uses the |<matlab:web([docroot,'/toolbox/aerotbx/ug/addviewpointaero.virtualrealityanimation.html']) addViewpoint>|
% method to create a new viewpoint named 'chaseView'. The new viewpoint
% will appear in the viewpoint pulldown menu in the virtual reality window
% as "View From Helicopter". Another call to |nodeInfo| shows the newly
% added node objects. The node is created as a child of the chase
% helicopter.
h.addViewpoint(h.Nodes{2}.VRNode,'children','chaseView','View From Helicopter');

%% Play Animation From Helicopter
% This code sets the orientation of the viewpoint via the vrnode object
% associated with the node object for the viewpoint. In this case, it will
% change the viewpoint to look out the right side of the helicopter at
% the plane.
setfield(h.Nodes{1}.VRNode,'orientation',[0 1 0 convang(160,'deg','rad')]); %#ok<SFLD,STFLD>
set(h.VRFigure,'Viewpoint','View From Helicopter');

%% Scene From Helicopter Viewpoint
% To view the scene from the helicopter viewpoint:
h3 = takeVRCapture(h.VRFigure);

%%
% This code plays the animation.
h.play();

%% Add ROUTE
% This code calls the |<matlab:web([docroot,'/toolbox/aerotbx/ug/addrouteaero.virtualrealityanimation.html']) addRoute>|
% method to add a ROUTE command to connect the plane position to the
% Camera1 node. This will allow for the "Ride on the Plane" viewpoint to function
% as intended.
h.addRoute('Plane','translation','Camera1','translation');

%% Add Another Body
% This code adds another helicopter to the scene. It also changes to
% another viewpoint to view all three bodies in the scene at once.
h.addNode('Lynx1',[matlabroot,'/toolbox/aero/astdemos/chaseHelicopter.wrl']);
set(h.VRFigure,'Viewpoint','See Whole Trajectory');
h.nodeInfo
%%
% Adjust newly added helicopter to sit above runway.
setfield(h.Node{2}.VRNode,'translation',[0 1.3 0]); %#ok<SFLD,STFLD>

%% Scene Viewing Whole Trajectory with All Bodies
% To view the whole trajectory with all bodies:
h4 = takeVRCapture(h.VRFigure);

%% Remove Body
% This code uses the |<matlab:web([docroot,'/toolbox/aerotbx/ug/removenodeaero.virtualrealityanimation.html']) removeNode>|
% method to remove the second helicopter. |removeNode| takes either the
% node name or node index (as obtained from |nodeInfo|). The associated
% inline node is removed as well.
h.removeNode('Lynx1');
set(h.VRFigure,'Viewpoint','See Whole Trajectory');
h.nodeInfo

%% Scene Viewing Whole Trajectory Third Body Removed
% To view the whole trajectory with the third body removed:
h5 = takeVRCapture(h.VRFigure);

%% Revert To Original World
% The original filename is stored in the |'VRWorldOldFilename'| property of
% the animation object. To bring up the original world, set |'VRWorldFilename'| to the original name
% and reinitializing it.
h.VRWorldFilename = h.VRWorldOldFilename{1};
h.initialize();

%% Close and Delete World
% To close and |<matlab:web([docroot,'/toolbox/aerotbx/ug/deleteaero.virtualrealityanimation.html']) delete>|
h.delete();

%%
%
close(h1, h2, h3, h4, h5);

displayEndOfDemoMessage(mfilename)