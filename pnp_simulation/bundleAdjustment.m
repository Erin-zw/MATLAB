function [R_opt, t_opt] = bundleAdjustment(points_3d, points_2d, K_mat, R_initial, t_initial, options)
% bundleAdjustment_matlab: 使用非线性优化精炼相机位姿。
%
% 本函数是 C++ g2o 中仅优化位姿（Pose-Only BA）的等效 MATLAB 实现。
% 它接收3D世界点、对应的2D图像点、相机内参以及一个初始的位姿估计，
% 然后通过最小化重投影误差来优化（精炼）这个位姿。
%
% 输入:
%   points_3d   - N x 3 的矩阵，包含 N 个三维世界坐标点。
%   points_2d   - N x 2 的矩阵，包含 N 个对应的二维图像坐标点。
%   K_mat       - 3 x 3 的相机内参矩阵。
%   R_initial   - 3 x 3 的初始旋转矩阵估计。
%   t_initial   - 3 x 1 的初始平移向量估计。
%   options     - (可选) lsqnonlin 的优化选项，如果未提供则使用默认值。
%
% 输出:
%   R_opt       - 3 x 3 的优化后的旋转矩阵。
%   t_opt       - 3 x 1 的优化后的平移向量。
%
% 需要:
%   - Optimization Toolbox (`lsqnonlin`)
%   - Computer Vision Toolbox (`cameraParameters`, `rotationMatrixToVector`, etc.)

%% --- 1. 参数校验和准备 ---
if ~is_toolbox_available('Optimization Toolbox') || ~is_toolbox_available('Computer Vision Toolbox')
    error('本函数需要 Optimization Toolbox 和 Computer Vision Toolbox。');
end

% g2o 中的 CameraParameters 对应 MATLAB 的 cameraParameters 对象
% 注意：'IntrinsicMatrix' 需要转置
camera_params = cameraParameters('IntrinsicMatrix', K_mat');

%% --- 2. 参数化位姿 (对应 g2o::VertexSE3Expmap) ---
% 将 (R, t) 转换为一个单一的 6x1 优化向量 [轴角; 平移]
rot_vec_initial = rotationMatrixToVector(R_initial);
x0 = [rot_vec_initial(:); t_initial(:)]; % 初始猜想

%% --- 3. 定义代价函数 (对应 g2o::EdgeProjectXYZ2UV) ---
% 代价函数计算的是观测值与当前估计下的投影值之间的误差（残差）
% 我们将固定的参数 (points_3d, points_2d, camera_params) 作为额外参数传递
cost_function = @(x) cost_function_reprojection(x, points_3d, points_2d, camera_params);

%% --- 4. 运行优化器 (对应 optimizer.optimize) ---
if nargin < 6 || isempty(options)
    % 如果没有提供选项，则创建一个与 g2o 设置类似的默认选项
    options = optimoptions('lsqnonlin', ...
        'Algorithm', 'levenberg-marquardt', ...
        'Display', 'off', ...          % 对应 g2o 的 setVerbose(true)
        'MaxIterations', 100, ...       % 对应 g2o 的 optimize(100)
        'FunctionTolerance', 1e-8, ...
        'StepTolerance', 1e-8);
end

% fprintf('--- 开始进行非线性优化 (MATLAB lsqnonlin) ---\n');
[x_opt, ~] = lsqnonlin(cost_function, x0, [], [], options);

%% --- 5. 从优化结果中恢复位姿 ---
rot_vec_opt = x_opt(1:3);
R_opt = rotationVectorToMatrix(rot_vec_opt);
t_opt = x_opt(4:6);

% fprintf('--- 优化完成 ---\n');
end


%% -----------------------------------------------------------------------
%                       局部代价函数定义
%  -----------------------------------------------------------------------
function errors = cost_function_reprojection(x, world_points, image_points, cam_params)
    % 1. 从优化向量 x 中解析出 R 和 t
    rot_vec = x(1:3);
    t_vec   = x(4:6);
    R_mat = rotationVectorToMatrix(rot_vec);

    % 2. 使用当前位姿 (R_mat, t_vec) 将3D点重投影到图像上
    reprojected_points = worldToImage(cam_params, R_mat, t_vec, world_points);
    
    % 3. 计算重投影点与观测点之间的误差 (残差)
    % g2o 中的信息矩阵是单位阵，等价于这里的直接相减
    error_matrix = reprojected_points - image_points;
    
    % 4. 将误差矩阵转换为一个列向量，以满足 lsqnonlin 的要求
    errors = error_matrix(:);
end

% 辅助函数，用于检查工具箱是否可用
function available = is_toolbox_available(toolbox_name)
    all_toolboxes = ver;
    available = any(strcmp({all_toolboxes.Name}, toolbox_name));
end