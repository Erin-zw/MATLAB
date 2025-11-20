function rotated_point = rotate_3d_point(point_3d, rotation_type, angle_degrees)
% ROTATE_3D_POINT Rotates a 3D point around a specified world axis.
%
% Inputs:
%   point_3d:       A 3x1 column vector representing the [X; Y; Z] coordinates
%                   of the point in the 3D space.
%   rotation_type:  A string specifying the type of rotation.
%                   Valid options: 'pitch' (around X-axis),
%                                  'yaw'   (around Y-axis),
%                                  'roll'  (around Z-axis).
%   angle_degrees:  The rotation angle in degrees (-180 to 180).
%                   Positive angle follows the right-hand rule for rotation
%                   around the respective axis.
%
% Output:
%   rotated_point:  A 3x1 column vector representing the [X'; Y'; Z']
%                   coordinates of the point after rotation.

% Validate input point_3d
if ~isnumeric(point_3d) || ~isequal(size(point_3d), [3,1])
    error('Input point_3d must be a 3x1 numeric column vector.');
end

% Validate input rotation_type
valid_rotation_types = {'pitch', 'yaw', 'roll'};
if ~ischar(rotation_type) && ~isstring(rotation_type) || ~ismember(lower(rotation_type), valid_rotation_types)
    error('Invalid rotation_type. Must be one of ''pitch'', ''yaw'', or ''roll''.');
end

% Validate input angle_degrees
if ~isnumeric(angle_degrees) || ~isscalar(angle_degrees) %|| angle_degrees < -180 || angle_degrees > 180
    % Allowing angles outside -180 to 180 as they are periodic.
    % If strict range is needed, uncomment the angle_degrees < -180 || angle_degrees > 180 check.
    error('Input angle_degrees must be a scalar numeric value.');
end

% Convert angle from degrees to radians
angle_rad = deg2rad(angle_degrees);

% Initialize rotation matrix as identity
R = eye(3);

% Determine the rotation matrix based on rotation_type
switch lower(rotation_type)
    case 'pitch' % Rotation around X-axis
        % Rx = [1      0            0;
        %       0 cos(theta) -sin(theta);
        %       0 sin(theta)  cos(theta)];
        R = [1, 0, 0;
             0, cos(angle_rad), -sin(angle_rad);
             0, sin(angle_rad), cos(angle_rad)];
        fprintf('Performing PITCH rotation around X-axis by %.2f degrees.\n', angle_degrees);

    case 'yaw'   % Rotation around Y-axis
        % Ry = [cos(theta)  0 sin(theta);
        %            0      1      0;
        %      -sin(theta) 0 cos(theta)];
        R = [cos(angle_rad), 0, sin(angle_rad);
             0, 1, 0;
             -sin(angle_rad), 0, cos(angle_rad)];
        fprintf('Performing YAW rotation around Y-axis by %.2f degrees.\n', angle_degrees);

    case 'roll'  % Rotation around Z-axis
        % Rz = [cos(theta) -sin(theta) 0;
        %       sin(theta)  cos(theta) 0;
        %            0           0     1];
        R = [cos(angle_rad), -sin(angle_rad), 0;
             sin(angle_rad), cos(angle_rad), 0;
             0, 0, 1];
        fprintf('Performing ROLL rotation around Z-axis by %.2f degrees.\n', angle_degrees);
end

% Perform the rotation
% rotated_point = R * point_3d;
% If R defines rotation of coordinate system, to rotate point P to P' in the *same* system,
% P' = R * P.
% If R defines rotation of point P to P' with respect to a fixed coordinate system,
% P' = R * P. This is what's usually meant.
rotated_point = R * point_3d;

end