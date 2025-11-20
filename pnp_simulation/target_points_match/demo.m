close all; clc; clear;
% 假设 addpath 已经设置好，或者 match_target_points.m 在当前文件夹
% addpath('path/to/your/function'); 

% --- 1. 准备工作 ---
XXw = define_target_A();
camera_params = cameraParameters('IntrinsicMatrix', [1600 0 0; 0 1600 0; 960 540 1]);
image_size = [1080, 1920];

% --- 2. 模拟场景 ---
max_angle_deg = 30;
rand_angles_rad = deg2rad((rand(1,3) - 0.5) * 2 * max_angle_deg);
R_gt = eul2rotm(rand_angles_rad, 'ZYX');
t_gt = [ (rand-0.5)*100; (rand-0.5)*100; 1200 + rand*600 ];
pose_gt = rigid3d(R_gt, t_gt');
pts_2d_ideal = worldToImage(camera_params, pose_gt.Rotation, pose_gt.Translation, XXw);
noise_level = 0.5;
detected_pts = pts_2d_ideal + randn(size(pts_2d_ideal)) * noise_level;

% --- 【新增】对检测到的点进行随机打乱处理 ---
fprintf('正在打乱检测点的顺序以验证算法鲁棒性...\n');
num_pts = size(detected_pts, 1);
random_indices = randperm(num_pts);
detected_pts_shuffled = detected_pts(random_indices, :);

% --- 3. 调用匹配函数 ---
fprintf('正在调用匹配函数...\n');
tic;
% 调用函数，并请求可视化
[ordered_points, success, message] = match_points(detected_pts_shuffled, true);
toc;

% 检查匹配是否成功
if ~success
    % 如果不成功，显示错误信息并终止程序
    error('匹配流程失败: %s', message);
end

fprintf('匹配流程成功完成: %s\n', message);
disp('按ID 1-14 排序后的点坐标:');
disp(ordered_points); % 只显示前5行看看


% --- 4. PnP算法求解相机位姿 ---
K = camera_params.IntrinsicMatrix';
normalized_pts = [(ordered_points(:,1) - K(1,3)) / K(1,1), ...
                  (ordered_points(:,2) - K(2,3)) / K(2,2)];

% 注意：SRPnP1需要 XXw' (3x14) 和 normalized_pts' (2x14)
[R_est_c2w, t_est_c2w] = SRPnP1(XXw', normalized_pts');

% --- 5. 位姿误差计算 ---
% 注意：需要将PnP求解出的 c2w (相机到世界) 位姿，转换为 w2c (世界到相机) 位姿，才能与真值比较
R_est_w2c = R_est_c2w';
t_est_w2c = t_est_c2w;

err = cal_pose_err([R_gt, t_gt], [R_est_w2c, t_est_w2c]);
fprintf('\nPnP算法计算得到的位姿误差:\n');
fprintf('  - 旋转误差: %.6f degrees\n', err(1));
fprintf('  - 平移误差: %.6f mm\n', err(2));