close all;
clc;
clear;

% 示例：
% 1. 定义一个原始3D点
original_pt = [1; 0; 0]; % 一个在X轴上的点

% 2. 绕Z轴 (Roll) 旋转90度
angle_roll = 90; % degrees
rotated_pt_roll = rotate_3d_point(original_pt, 'roll', angle_roll);
disp('Original point:'); disp(original_pt');
disp(['Point after rolling by ', num2str(angle_roll), ' degrees:']); disp(rotated_pt_roll');
% 预期结果: [0; 1; 0] (点 (1,0,0) 绕Z轴旋转90度会到 (0,1,0))

% 3. 绕Y轴 (Yaw) 旋转90度 (基于原始点)
angle_yaw = 90; % degrees
rotated_pt_yaw = rotate_3d_point(original_pt, 'yaw', angle_yaw);
disp(['Point after yawing by ', num2str(angle_yaw), ' degrees (from original):']); disp(rotated_pt_yaw');
% 预期结果: [0; 0; -1] (点 (1,0,0) 绕Y轴旋转90度会到 (0,0,-1))

% 4. 绕X轴 (Pitch) 旋转45度 (基于原始点)
angle_pitch = 45; % degrees
another_pt = [0; 1; 0]; % 一个在Y轴上的点
rotated_pt_pitch = rotate_3d_point(another_pt, 'pitch', angle_pitch);
disp('Another original point:'); disp(another_pt');
disp(['Point after pitching by ', num2str(angle_pitch), ' degrees:']); disp(rotated_pt_pitch');
% 预期结果: [0; cos(45); sin(45)] = [0; 0.7071; 0.7071] (点 (0,1,0) 绕X轴旋转45度)

% 5. 尝试一个无效的旋转类型
try
    rotate_3d_point(original_pt, 'tilt', 30);
catch ME
    disp('Error caught as expected:');
    disp(ME.message);
end