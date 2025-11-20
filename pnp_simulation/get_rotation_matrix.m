function R = get_rotation_matrix(rotation_type, angle_degrees)
% GET_ROTATION_MATRIX Returns the 3x3 rotation matrix for a given axis and angle.
%
% Inputs:
%   rotation_type:  'pitch', 'yaw', or 'roll'.
%   angle_degrees:  Rotation angle in degrees.
%
% Output:
%   R:              3x3 rotation matrix.

    angle_rad = deg2rad(angle_degrees);
    R = eye(3); % Default to identity, though it will be overwritten
    switch lower(rotation_type)
        case 'pitch' % Around X
            R = [1, 0, 0;
                 0, cos(angle_rad), -sin(angle_rad);
                 0, sin(angle_rad), cos(angle_rad)];
        case 'yaw'   % Around Y
            R = [cos(angle_rad), 0, sin(angle_rad);
                 0, 1, 0;
                 -sin(angle_rad), 0, cos(angle_rad)];
        case 'roll'  % Around Z
            R = [cos(angle_rad), -sin(angle_rad), 0;
                 sin(angle_rad), cos(angle_rad), 0;
                 0, 0, 1];
        otherwise
            error('Invalid rotation_type. Must be one of ''pitch'', ''yaw'', or ''roll''.');
    end
end