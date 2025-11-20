close all; clc; clear;

% 确保必要的函数和工具箱可用
addpath SRPnP;
addpath target_points_match;
addpath others;

% --- 1. 准备工作 ---
XXw = define_target_A(false); % 3D 世界坐标点 (N x 3)
image_size = [1080, 1920];
K_mat = [1600 0 960; 0 1600 540; 0 0 1];
% 使用 Computer Vision Toolbox 的 cameraParameters 对象，方便投影
camera_params = cameraParameters('IntrinsicMatrix', K_mat', 'ImageSize', image_size);

% --- 2. 模拟场景 (生成真值) ---
max_angle_deg = 30;
rand_angles_rad = deg2rad((rand(1,3) - 0.5) * 2 * max_angle_deg);
R_gt = eul2rotm(rand_angles_rad, 'ZYX'); % 真实旋转
t_gt = [ 0; 0; 1500 ];                   % 真实平移

% --- 3. 为SRPnP准备输入数据 ---
pts_2d_ideal = worldToImage(camera_params, R_gt, t_gt, XXw);
noise_level = 0.2; % 噪声水平
pts_2d_noisy = pts_2d_ideal + randn(size(pts_2d_ideal)) * noise_level;
diff_abs = abs(pts_2d_noisy - pts_2d_ideal);

% SRPnP的输入格式要求
U = XXw'; % 3xN
u_homo = [pts_2d_noisy'; ones(1, size(pts_2d_noisy, 1))]; % 3xN
uu = K_mat \ u_homo; % 归一化坐标
uu = uu(1:2, :);     % 2xN

% --- 4. 使用SRPnP求解初始位姿 ---
% 注意：SRPnP1.m的输出是 R' 和 t
[R_srpnp_T, t_srpnp] = SRPnP1(U, uu);
R_srpnp = R_srpnp_T'; % 得到标准的旋转矩阵 R

fprintf('--- 初始位姿 (SRPnP) ---\n');
error_srpnp = cal_pose_err([R_srpnp t_srpnp], [R_gt t_gt]);
fprintf('旋转误差: %.4f deg, 平移误差: %.4f\n', error_srpnp(1), error_srpnp(2));


% =========================================================================
% --- 5. 使用重投影误差进行非线性优化 ---
% =========================================================================
fprintf('\n--- 开始进行非线性优化 ---\n');

% 步骤 A: 将位姿参数化
% 我们需要将 (R, t) 转换为一个单一的向量以供优化器使用。
% 标准做法是：旋转 -> 轴角表示(3个值), 平移 -> 向量(3个值)
% 总共6个参数: x = [omega_x, omega_y, omega_z, t_x, t_y, t_z]
rot_vec_srpnp = rotationMatrixToVector(R_srpnp); % 轴角向量

% =============================  修改此处  ==============================
% 原始错误行: x0 = [rot_vec_srpnp; t_srpnp]; 
% 修改后:
x0 = [rot_vec_srpnp(:); t_srpnp(:)]; % 初始参数猜想 (6x1向量)
% =====================================================================

% 步骤 B: 定义代价函数 (重投影误差)
% 代价函数接收6x1的参数向量x，并返回一个 2N x 1 的误差向量。
% (每个点有x, y两个方向的误差)
reprojection_error_func = @(x) cost_function_reprojection(x, XXw, pts_2d_noisy, camera_params);

% 步骤 C: 设置优化器并运行
options = optimoptions('lsqnonlin', 'Display', 'iter', 'Algorithm', 'levenberg-marquardt', 'MaxIterations', 50);
[x_opt, resnorm_opt, residual, exitflag, output] = lsqnonlin(reprojection_error_func, x0, [], [], options);

% 步骤 D: 从优化结果中恢复位姿 (R_opt, t_opt)
rot_vec_opt = x_opt(1:3);
R_opt = rotationVectorToMatrix(rot_vec_opt); % 从轴角恢复旋转矩阵
t_opt = x_opt(4:6);

% --- 6. 比较和评估结果 ---
fprintf('\n--- 优化完成，评估结果 ---\n');

% 6.1. 比较位姿与真值的误差
fprintf('位姿误差对比:\n');
error_opt = cal_pose_err([R_opt t_opt], [R_gt t_gt]);
fprintf('         | 旋转误差(deg) | 平移误差 \n');
fprintf('-----------------------------------------\n');
fprintf('SRPnP    | %-15.4f | %-15.4f\n', error_srpnp(1), error_srpnp(2));
fprintf('优化后   | %-15.4f | %-15.4f\n', error_opt(1), error_opt(2));

% 6.2. 比较重投影误差
err_vec_srpnp = reprojection_error_func(x0);
err_vec_opt = residual; % lsqnonlin直接返回了最终的残差

mean_reproj_err_srpnp = mean(sqrt(sum(reshape(err_vec_srpnp, 2, [])'.^2, 2)));
mean_reproj_err_opt = mean(sqrt(sum(reshape(err_vec_opt, 2, [])'.^2, 2)));

fprintf('\n平均重投影误差对比 (像素):\n');
fprintf('-----------------------------------------\n');
fprintf('SRPnP    | %.4f\n', mean_reproj_err_srpnp);
fprintf('优化后   | %.4f\n', mean_reproj_err_opt);


%% -----------------------------------------------------------------------
%                       代价函数定义 (可放在文件末尾)
%  -----------------------------------------------------------------------
function errors = cost_function_reprojection(x, world_points, image_points, cam_params)
    % 1. 从参数向量 x 中解析出 R 和 t
    rot_vec = x(1:3);
    t_vec   = x(4:6);
    
    try
        % 将轴角向量转换为旋转矩阵
        R_mat = rotationVectorToMatrix(rot_vec);
    catch
        % 如果旋转向量为0，可能会出问题，虽然不太可能
        R_mat = eye(3);
    end

    % 2. 使用当前位姿 (R_mat, t_vec) 将3D点重投影到图像上
    reprojected_points = worldToImage(cam_params, R_mat, t_vec, world_points);
    
    % 3. 计算重投影点与观测点之间的误差
    error_matrix = reprojected_points - image_points; % 得到 N x 2 的误差矩阵
    
    % 4. 将误差矩阵转换为一个列向量，以满足 lsqnonlin 的要求
    errors = error_matrix(:); % 变成 (2*N) x 1 的向量
end