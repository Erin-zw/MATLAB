close all; clc; clear;

% 将包含 bundleAdjustment_matlab.m 的文件夹添加到路径
% addpath('path/to/your/function'); 

%% --- 1. 生成模拟数据 ---
% (与 C++ 示例中的 points_3d, points_2d, K 对应)
fprintf('--- 1. 生成模拟数据 ---\n');

% 相机内参
K_mat = [1600 0 960; 0 1600 540; 0 0 1];

% 3D 世界点
N_points = 50;
points_3d = (rand(N_points, 3) - 0.5) * 100;
points_3d(:,3) = points_3d(:,3) + 500; % 让点都在相机前方

% 真实的相机位姿 (Ground Truth)
R_gt = eul2rotm(deg2rad([10, -15, 5]), 'ZYX');
t_gt = [10; -5; 100];

% 投影到图像平面，生成理想的 2D 点
cam_params_gt = cameraParameters('IntrinsicMatrix', K_mat');
points_2d_ideal = worldToImage(cam_params_gt, R_gt, t_gt, points_3d);

% 为 2D 点增加高斯噪声，模拟真实观测
noise_level = 1.5; % 像素噪声
points_2d_noisy = points_2d_ideal + randn(size(points_2d_ideal)) * noise_level;

%% --- 2. 创建一个带噪声的初始位姿估计 ---
% (对应 C++ 函数的输入 R 和 t)
fprintf('--- 2. 创建带噪声的初始位姿 ---\n');
% 在真实旋转上增加一点扰动
rot_noise_deg = 5;
rot_noise_rad = deg2rad((rand(1,3) - 0.5) * 2 * rot_noise_deg);
R_noise = eul2rotm(rot_noise_rad, 'ZYX');
R_initial = R_noise * R_gt;

% 在真实平移上增加一点扰动
trans_noise = 10;
t_initial = t_gt + (rand(3,1) - 0.5) * 2 * trans_noise;

% -- 将 struct 转换为 4x4 矩阵 --
T_initial = [R_initial, t_initial; 0, 0, 0, 1];
T_gt      = [R_gt,      t_gt;      0, 0, 0, 1];


% 计算初始误差
err_initial = cal_pose_err(T_initial, T_gt); 
fprintf('初始旋转误差: %.4f deg, 初始平移误差: %.4f%%\n', err_initial(1), err_initial(2));


%% --- 3. 调用 MATLAB 版的 Bundle Adjustment 函数 ---
fprintf('\n--- 3. 调用 bundleAdjustment_matlab ---\n');
[R_opt, t_opt] = bundleAdjustment(points_3d, points_2d_noisy, K_mat, R_initial, t_initial);

%% --- 4. 评估优化结果 ---
fprintf('\n--- 4. 评估优化结果 ---\n');
T_optimized = [R_opt, t_opt; 0, 0, 0, 1];
err_optimized = cal_pose_err(T_optimized, T_gt);

fprintf('         | 旋转误差(deg) | 平移误差(%%) \n');
fprintf('------------------------------------------\n');
fprintf('优化前   | %-15.4f | %-15.4f\n', err_initial(1), err_initial(2));
fprintf('优化后   | %-15.4f | %-15.4f\n', err_optimized(1), err_optimized(2));

% 为了使用 cal_pose_err，我假设您有一个类似的误差计算函数
% 如果没有，可以简单地计算角度差和向量距离
% 
% function err = cal_pose_err(pose1, pose2)
%     % 计算旋转误差（角度）
%     R_diff = pose1.Rotation' * pose2.Rotation;
%     angle_rad = acos((trace(R_diff) - 1) / 2);
%     err(1) = rad2deg(angle_rad);
%     % 计算平移误差（百分比）
%     err(2) = norm(pose1.Translation - pose2.Translation) / norm(pose2.Translation) * 100;
% end