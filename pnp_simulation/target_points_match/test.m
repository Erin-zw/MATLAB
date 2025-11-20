close all; clc; clear;

% --- 1. 定义已知参数 ---

% a) 2D图像点 (像素)
p = [1125; 620]; 

% b) 相机内参矩阵 K
fx = 1600; fy = 1600;
cx = 960;  cy = 540;
K = [fx,  0, cx;
      0, fy, cy;
      0,  0,  1];

% c) 相机外参 (位姿 R, t)
% 假设相机相对于世界坐标系，先绕Y轴转了10度，然后平移
R = eul2rotm(deg2rad([0, 10, 0]), 'ZYX');
t = [50; 20; 1500]; % 世界原点在相机系下的坐标 (mm)

% d) 已知的深度值 (相机坐标系下的Zc)
Zc = 2000; % 假设这个点距离相机2000mm

fprintf('目标：从2D点 p=[%.f, %.f] 和深度 Zc=%.f 反推3D世界坐标 P_world\n\n', p(1), p(2), Zc);

% --- 2. Step-by-Step 计算 ---

% 第1步: 反投影
p_homo = [p; 1];
p_normalized = inv(K) * p_homo;
fprintf('Step 1: 归一化相机坐标 p_normalized = [%.4f; %.4f; %.4f]\n', p_normalized);

% 第2步: 恢复相机坐标系下的3D点
P_cam = Zc * p_normalized;
fprintf('Step 2: 相机坐标系下的3D点 P_cam = [%.2f; %.2f; %.2f]\n', P_cam);

% 第3步: 变换回世界坐标系
P_world = R' * (P_cam - t);
fprintf('Step 3: 最终的世界坐标 P_world = [%.2f; %.2f; %.2f]\n\n', P_world);


% --- 3. 验证 (非常重要！) ---
% 我们用计算出的 P_world 和内外参，正向投影一次，看是否能得到原始的p

fprintf('--- 验证过程 ---\n');
% a) 将世界点变换到相机坐标系
P_cam_check = R * P_world + t;
fprintf('验证: 变换回相机坐标 P_cam_check = [%.2f; %.2f; %.2f] (应与P_cam一致)\n', P_cam_check);

% b) 将相机系下的3D点投影到图像
p_homo_check = K * P_cam_check;
p_check = p_homo_check(1:2) / p_homo_check(3); % 归一化
fprintf('验证: 重投影回图像坐标 p_check = [%.2f; %.2f] (应与原始p一致)\n', p_check);