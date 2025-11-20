close all;
clc;
clear;

% --- 添加必要的路径 ---
addpath others;
addpath epnp;  
addpath SRPnP;
warning off;

% --- 实验参数 ---
npt = 7;         % 固定点数为7
num = 1000;       % 重复实验的次数
nl = 2;          % 图像噪声水平

% --- 选择要测试的单个方法 ---
% 假设我们选择 EPnP (在原始列表中的第一个)
% 您可以根据需要更改 selected_method_index
selected_method_index = 2; 

all_method_names = {'EPnP_GN','SRPnP1'};
all_method_funcs = {@EPnP_GN, @SRPnP1};

% 创建只包含选定方法的 method_list
selected_method = struct(...
    'name', all_method_names{selected_method_index}, ...
    'f', all_method_funcs{selected_method_index}, ...
    'r', zeros(1, num), ... % 用于存储单次点数配置下，num次重复实验的旋转误差
    't', zeros(1, num), ... % 用于存储单次点数配置下，num次重复实验的平移误差
    'mean_r', 0, ...        % 存储平均旋转误差
    'mean_t', 0, ...        % 存储平均平移误差
    'med_r', 0, ...         % 存储中位数旋转误差
    'med_t', 0, ...         % 存储中位数平移误差
    'std_r', 0, ...         % 存储标准差旋转误差
    'std_t', 0 ...          % 存储标准差平移误差
);

fprintf('Testing method: %s with npt = %d\n', selected_method.name, npt);

index_fail = []; % 用于记录失败的实验迭代

% --- 实验主循环 (只针对选定的npt和方法) ---
for j = 1:num
    
    % camera's parameters
    width = 640;
    height = 480;
    % f_cam不是直接的物理焦距
    % 如果有一个物理焦距为 F_physical 毫米的镜头，和一个像素尺寸为 s 毫米的传感器，那么代码中的 f_cam 大致对应于 F_physical / s
    % f_cam是以像素为单位的焦距 即 f_pixels = 8mm / 0.01mm/pixel = 800 pixels
    f_cam = 800; % 焦距
    
    % generate 3d coordinates in world space (Xw)
    % 这些点位于 Z=0 的平面上，X和Y坐标在 [-2, 2] 之间随机生成。
    XXw = [xrand(2,npt,[-2 2]); zeros(1,npt)]; % 世界坐标系下的3D点 (Z_w = 0)


    % 长度单位为m
    % XXw = [ -0.0125, 0.0125,  0, 0, -0.0125, 0.0125, 0;
    %         -0.100,  -0.100, -0.0125, 0.0125, 0.100, 0.100, 0.125;
    %          0.050,  0.050,  0,   0, 0.025, 0.025, 0.025 ];
    
    % 长度单位为cm
    % XXw = [ -1.25, 1.25,  0, 0, -1.25, 1.25, 0;
    %     -10,  -10, -1.25, 1.25, 10, 10, 12.5;
    %      5,  5,  0,   0, 2.5, 2.5, 2.5 ];

    % 长度单位为mm
    % XXw = [ -12.5, 12.5,  0, 0, -12.5, 12.5, 0;
    %     -100,  -100, -12.5, 12.5, 100, 100, 125;
    %      50,  50,  0,   0, 25, 25, 25 ];


    
    % generate random camera pose (R_cw, t_cw)
    R_gt = rodrigues(randn(3,1)); % 真实旋转矩阵 (世界到相机)
    t_gt = [rand-0.5;rand-0.5;rand*8+4]; % 真实平移向量 (世界到相机)
    
    % transform 3D points to camera coordinate system (Xc)
    Xc = R_gt * XXw + repmat(t_gt,1,npt); % Xc = R_cw * Xw + t_cw
    
    % projection to image plane
    xx_ideal = [Xc(1,:)./Xc(3,:); Xc(2,:)./Xc(3,:)] * f_cam; % 理想像素坐标
    
    % add noise and normalize
    xx_noisy_pixels = xx_ideal + randn(2,npt) * nl; % 带噪声的像素坐标

    mre = calculate_mean_reprojection_error(xx_ideal, xx_noisy_pixels);

    xx_normalized_noisy = xx_noisy_pixels ./ f_cam;    % 归一化的带噪声图像坐标
    
    % pose estimation using the selected PnP method
    try
        [R_est_all, t_est_all] = selected_method.f(XXw, xx_normalized_noisy);
    catch ME % 捕获错误信息
        fprintf('    The solver - %s - encountered an internal error in iteration %d! Message: %s\n', ...
                selected_method.name, j, ME.message);
        index_fail = [index_fail, j];
        continue; % 跳过当前迭代
    end
    
    % check if the solver returned a solution
    if isempty(t_est_all) || size(t_est_all,2) < 1
        fprintf('    The solver - %s - returned no solution in iteration %d!\n', selected_method.name, j);
        index_fail = [index_fail, j];
        continue; % 跳过当前迭代
    end
    
    % choose the solution with the smallest error (if multiple solutions are returned)
    min_error_sum = inf;
    best_y_error = [inf; inf]; % [rotation_error; translation_error]
    
    for sol_idx = 1:size(t_est_all,2) % 假设 t_est_all 的列数代表解的数量
        if size(R_est_all,3) >= sol_idx % 确保 R_est_all 也有对应的解
            R_est_current = R_est_all(:,:,sol_idx);
            t_est_current = t_est_all(:,sol_idx);

            % Ensure R_est_current is a valid rotation matrix (optional but good practice)
            % [U,~,V] = svd(R_est_current);
            % R_est_current = U*V';
            % if det(R_est_current) < 0
            %    R_est_current = U * diag([1,1,-1]) * V';
            % end

            current_pose_error = cal_pose_err([R_est_current t_est_current], [R_gt t_gt]);
            
            if sum(current_pose_error) < min_error_sum
                min_error_sum = sum(current_pose_error);
                best_y_error = current_pose_error;
            end
        else % R_est_all 和 t_est_all 的解数量不匹配
             fprintf('    Warning: Mismatch in number of solutions for R and t in iteration %d, solution %d.\n', j, sol_idx);
        end
    end
    
    % store errors for the current iteration
    selected_method.r(j) = best_y_error(1);
    selected_method.t(j) = best_y_error(2);
    
    showpercent(j,num);
end
fprintf('\n');

% --- Process and display results ---
% Remove failed trials
valid_indices = true(1, num);
valid_indices(index_fail) = false;

r_errors = selected_method.r(valid_indices);
t_errors = selected_method.t(valid_indices);

if isempty(r_errors)
    fprintf('No valid trials completed for method %s.\n', selected_method.name);
else
    % Calculate statistics
    selected_method.mean_r = mean(r_errors);
    selected_method.mean_t = mean(t_errors);
    selected_method.med_r = median(r_errors);
    selected_method.med_t = median(t_errors);
    selected_method.std_r = std(r_errors);
    selected_method.std_t = std(t_errors);

    % Display statistics
    fprintf('Results for method: %s (npt = %d, %d successful trials out of %d):\n', ...
            selected_method.name, npt, length(r_errors), num);
    fprintf('  Rotation Error (degrees):\n');
    fprintf('    Mean:   %.4f\n', selected_method.mean_r);
    fprintf('    Median: %.4f\n', selected_method.med_r);
    fprintf('    StdDev: %.4f\n', selected_method.std_r);
    fprintf('  Translation Error (%%):\n'); % Assuming cal_pose_err returns t_err in percentage
    fprintf('    Mean:   %.4f\n', selected_method.mean_t);
    fprintf('    Median: %.4f\n', selected_method.med_t);
    fprintf('    StdDev: %.4f\n', selected_method.std_t);

    % --- Optional: Plotting (Histogram of errors) ---
    if ~isempty(r_errors)
        figure('color','w', 'Name', sprintf('%s - Rotation Errors (npt=%d)', selected_method.name, npt));
        histogram(r_errors, 20); % 20 bins for the histogram
        title(sprintf('%s - Rotation Error Distribution (npt=%d)', selected_method.name, npt));
        xlabel('Rotation Error (degrees)');
        ylabel('Frequency');
        grid on;

        figure('color','w', 'Name', sprintf('%s - Translation Errors (npt=%d)', selected_method.name, npt));
        histogram(t_errors, 20);
        title(sprintf('%s - Translation Error Distribution (npt=%d)', selected_method.name, npt));
        xlabel('Translation Error (%)');
        ylabel('Frequency');
        grid on;
    end
end