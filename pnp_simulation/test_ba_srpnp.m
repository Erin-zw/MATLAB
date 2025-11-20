close all; clc; clear;

% --- 确保所有必要的工具箱和路径都已添加 ---
% 假设 SRPnP 和 bundleAdjustment_matlab.m 都在 MATLAB 路径上
addpath('SRPnP');       % 包含 SRPnP1.m 的文件夹
addpath('others');      % 包含 cal_pose_err.m 的文件夹
% addpath('path/to/your/bundleAdjustment_matlab');

%% --- 1. 生成模拟数据 ---
fprintf('--- 1. 生成模拟数据 ---\n');

% 相机内参
K_mat = [1600 0 960; 0 1600 540; 0 0 1];
cam_params = cameraParameters('IntrinsicMatrix', K_mat');

% 3D 世界点 (与之前的例子保持一致)
N_points = 50;
points_3d = (rand(N_points, 3) - 0.5) * 100;
points_3d(:,3) = points_3d(:,3) + 500; % 让点都在相机前方

% 真实的相机位姿 (Ground Truth)
R_gt = eul2rotm(deg2rad([10, -15, 5]), 'ZYX');
t_gt = [10; -5; 100];
T_gt = [R_gt, t_gt; 0, 0, 0, 1]; % 用于误差计算

% 投影到图像平面，并添加噪声
points_2d_ideal = worldToImage(cam_params, R_gt, t_gt, points_3d);
noise_level = 1.5; % 像素噪声
points_2d_noisy = points_2d_ideal + randn(size(points_2d_ideal)) * noise_level;


%% --- 2. 使用 SRPnP 算法计算初始位姿 ---
fprintf('\n--- 2. 使用 SRPnP 计算初始位姿 ---\n');

% --- 准备 SRPnP 的输入数据格式 ---
% 世界点 U: 3xN
U = points_3d'; 

% 归一化图像点 uu: 2xN
% 首先转为齐次坐标
pts_homo = [points_2d_noisy'; ones(1, size(points_2d_noisy, 1))];
% 使用内参矩阵的逆进行归一化
pts_normalized_homo = K_mat \ pts_homo;
% 取前两行
uu = pts_normalized_homo(1:2, :);

% --- 调用 SRPnP ---
% 注意：根据 SRPnP 的实现，输出可能是 R' 和 t
[R_srpnp_T, t_srpnp] = SRPnP1(U, uu);

% 转换为标准的 R (3x3) 和 t (3x1)
R_initial = R_srpnp_T';
t_initial = t_srpnp(:); % 确保是列向量

% 计算 SRPnP 得到的初始位姿的误差
T_initial_srpnp = [R_initial, t_initial; 0, 0, 0, 1];
err_initial = cal_pose_err(T_initial_srpnp, T_gt);
fprintf('SRPnP 初始旋转误差: %.4f deg, 初始平移误差: %.4f%%\n', err_initial(1), err_initial(2));


%% --- 3. 调用 MATLAB 版的 Bundle Adjustment 函数进行精炼 ---
fprintf('\n--- 3. 调用 bundleAdjustment_matlab ---\n');

% 将 SRPnP 的输出作为 BA 的输入
[R_opt, t_opt] = bundleAdjustment(points_3d, points_2d_noisy, K_mat, R_initial, t_initial);

%% --- 4. 评估优化结果 ---
fprintf('\n--- 4. 评估优化结果 ---\n');

% 将优化后的结果组合成 4x4 矩阵
T_optimized = [R_opt, t_opt; 0, 0, 0, 1];
err_optimized = cal_pose_err(T_optimized, T_gt);

fprintf('\n最终结果对比:\n');
fprintf('         | 旋转误差(deg) | 平移误差(%%) \n');
fprintf('------------------------------------------\n');
fprintf('SRPnP    | %-15.4f | %-15.4f\n', err_initial(1), err_initial(2));
fprintf('优化后   | %-15.4f | %-15.4f\n', err_optimized(1), err_optimized(2));

% 为了便于理解，我们也可以看看如果从一个非常差的初始值开始会怎样
fprintf('\n--- 额外测试: 从一个差的初始值开始优化 ---\n');
R_bad = eye(3);
t_bad = [0;0; mean(points_3d(:,3))]; % 猜测相机在原点，朝向 Z 轴
[R_opt_from_bad, t_opt_from_bad] = bundleAdjustment(points_3d, points_2d_noisy, K_mat, R_bad, t_bad);
T_opt_from_bad = [R_opt_from_bad, t_opt_from_bad; 0, 0, 0, 1];
err_opt_from_bad = cal_pose_err(T_opt_from_bad, T_gt);
fprintf('从一个差的初始值优化后: 旋转误差 %.4f deg, 平移误差 %.4f%%\n', err_opt_from_bad(1), err_opt_from_bad(2));
fprintf('这说明了一个好的初始值对于非线性优化的重要性。\n');


% --- 假设的 cal_pose_err 函数 ---
% function err = cal_pose_err(T1, T2)
%     R1 = T1(1:3, 1:3); t1 = T1(1:3, 4);
%     R2 = T2(1:3, 1:3); t2 = T2(1:3, 4);
% 
%     % 旋转误差
%     R_diff = R1' * R2;
%     angle_rad = acos(min(1.0, (trace(R_diff) - 1) / 2));
%     err(1) = rad2deg(angle_rad);
%     
%     % 平移误差
%     err(2) = norm(t1 - t2) / norm(t2) * 100;
% end