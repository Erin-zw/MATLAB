close all;
clc;
clear;

% --- 添加必要的路径 ---
addpath others;
addpath epnp;   % EPnP_GN
addpath SRPnP;  % SRPnP1
addpath lhm;    % LHM
addpath RPnP;   % RPnP
addpath OPnP;   % OPnP
addpath dls_pnp_matlab; % DLS (dls_pnp_all)
addpath ASPnP_v1_1; % ASPnP
warning off;

% --- 实验参数 ---
npt_fixed = 16;       % 固定点数
num_experiments = 1000; % 总共进行100次独立的随机旋转实验
num_trials_per_exp = 100; % 对于每个随机旋转，重复实验的次数 (减少抖动)
noise_level = 0.1;      % 图像噪声水平 (像素)

% --- 【修改】定义固定的相机与世界坐标系的平移关系 ---
t_gt_fixed = [0; 0; 3000];

% --- 定义方法列表 ---
method_names      = {'SRPnP1'};
method_f_handles  = {@SRPnP1};
color_codes       = {'r','g','b','c','m',[1,0.502,0]}; % 为箱形图准备颜色

% --- 【修改】初始化存储结果的结构体 (只存旋转误差) ---
results = struct();
for k_method = 1:length(method_names)
    results.(method_names{k_method}).all_rotation_errors_deg = [];
end

% 选择点云分布（平面或一般情况）
% 平面情况
% XXw_model = [xrand(2,npt_fixed,[-75 75]); zeros(1,npt_fixed)];
% 一般情况
XXw_model = [xrand(1,npt_fixed,[-150 150]); xrand(1,npt_fixed,[-150 150]); xrand(1,npt_fixed,[0 100])];

f_cam = 7060;

% --- 外层循环：遍历不同的独立实验 ---
for idx_exp = 1:num_experiments
    
    fprintf('Testing RANDOM ROTATION experiment %d/%d (npt = %d)\n', idx_exp, num_experiments, npt_fixed);

    % --- 生成一个随机的旋转矩阵 R_gt ---
    max_angle_deg = 30;
    rand_angles_rad = deg2rad((rand(1,3) - 0.5) * 2 * max_angle_deg);
    R_gt_current = eul2rotm(rand_angles_rad, 'ZYX');

    if det(R_gt_current) < 0
        R_gt_current(:,1) = -R_gt_current(:,1); % 确保是旋转矩阵而不是反射
    end

    XXw_model = [xrand(1,npt_fixed,[-150 150]); xrand(1,npt_fixed,[-150 150]); xrand(1,npt_fixed,[0 100])];
    
    % --- 【修改】使用固定的平移向量 ---
    t_gt_current = t_gt_fixed;

    for k_method = 1:length(method_names)
        current_method_name = method_names{k_method};
        current_method_f = method_f_handles{k_method};
        
        temp_rot_errors_for_current_exp = NaN(1, num_trials_per_exp);
        num_successful_trials = 0;

        % --- 内层循环：重复实验以减少噪声抖动 ---
        for j_trial = 1:num_trials_per_exp
            
            Xc = R_gt_current * XXw_model + repmat(t_gt_current, 1, npt_fixed);
            
            if any(Xc(3,:) <= 1e-3)
                 continue;
            end

            xx_ideal = [Xc(1,:)./Xc(3,:); Xc(2,:)./Xc(3,:)] * f_cam;
            xx_noisy_pixels = xx_ideal + randn(2, npt_fixed) * noise_level;
            xx_normalized_noisy = xx_noisy_pixels ./ f_cam;
            
            R_est = NaN(3,3);
            t_est = NaN(3,1);

            try
                [R_est_all_solutions, t_est_all_solutions] = current_method_f(XXw_model, xx_normalized_noisy);
                
                if isempty(t_est_all_solutions) || size(t_est_all_solutions,2) < 1
                    % No solution
                else
                    min_rot_err = inf;
                    for sol_idx = 1:size(t_est_all_solutions,2)
                        if size(R_est_all_solutions,3) >= sol_idx
                            R_sol = R_est_all_solutions(:,:,sol_idx);
                            t_sol = t_est_all_solutions(:,sol_idx);
                            
                            R_err_mat = R_sol' * R_gt_current;
                            rot_err_rad_sol = abs(acos((trace(R_err_mat) - 1) / 2));
                            
                            if rot_err_rad_sol < min_rot_err
                                min_rot_err = rot_err_rad_sol;
                                R_est = R_sol;
                                t_est = t_sol;
                            end
                        end
                    end
                end
            catch ME
                % PnP 内部错误
            end

            if ~all(isnan(R_est(:))) % 如果PnP成功
                % --- 【修改】只计算和存储旋转误差 ---
                R_error_matrix = R_est' * R_gt_current;
                rotation_error_rad = acos((trace(R_error_matrix) - 1) / 2);
                rotation_error_deg = rad2deg(rotation_error_rad);
                
                temp_rot_errors_for_current_exp(j_trial) = rotation_error_deg;
                num_successful_trials = num_successful_trials + 1;
            end
        end % j_trial loop
        
        valid_rot_errors = temp_rot_errors_for_current_exp(~isnan(temp_rot_errors_for_current_exp));
        
        results.(current_method_name).all_rotation_errors_deg = ...
            [results.(current_method_name).all_rotation_errors_deg, valid_rot_errors];
        
        if num_successful_trials > 0
            fprintf('  Method %s: %d successful trials. Mean Rot Err: %.3f deg\n', ...
                current_method_name, num_successful_trials, mean(valid_rot_errors));
        else
            fprintf('  Method %s: 0 successful trials.\n', current_method_name);
        end

    end % k_method loop
end % idx_exp loop

% --- 【修改】计算和显示总的旋转误差统计 ---
fprintf('\n--- Overall Rotation Performance Summary (over %d random rotations) ---\n', num_experiments);
for k_method = 1:length(method_names)
    method_name = method_names{k_method};
    
    mean_rot_err = mean(results.(method_name).all_rotation_errors_deg);
    std_rot_err = std(results.(method_name).all_rotation_errors_deg);
    median_rot_err = median(results.(method_name).all_rotation_errors_deg);
    
    fprintf('Method: %s\n', method_name);
    fprintf('  Rotation Error: Mean=%.4f, StdDev=%.4f, Median=%.4f (degrees)\n', ...
        mean_rot_err, std_rot_err, median_rot_err);
end

% --- 【修改】结果可视化：只绘制旋转误差箱形图 ---

% 准备箱形图的数据
rot_error_data_matrix = [];
max_len = 0;
for k = 1:length(method_names)
    max_len = max(max_len, length(results.(method_names{k}).all_rotation_errors_deg));
end
for k = 1:length(method_names)
    current_rot_errs = results.(method_names{k}).all_rotation_errors_deg;
    rot_error_data_matrix(:, k) = [current_rot_errs, NaN(1, max_len - length(current_rot_errs))];
end

% 绘制旋转误差箱形图
figure('Name', sprintf('Rotation Error Distribution (npt=%d, noise=%.1fpx)', npt_fixed, noise_level), 'color', 'w');
boxplot(rot_error_data_matrix, 'Labels', method_names, 'Colors', 'k');
h = findobj(gca,'Tag','Box');
% 为了颜色兼容性，反向遍历句柄
for j=1:length(h)
   patch(get(h(j),'XData'),get(h(j),'YData'),color_codes{length(h)-j+1},'FaceAlpha',.5);
end
ylabel('Rotation Error (degrees)');
title(sprintf('Rotation Error Distribution (npt=%d, noise=%.1fpx, fixed translation)', npt_fixed, noise_level));
grid on;
ylim([0, max(1, quantile(rot_error_data_matrix(:), 0.99) * 1.2)]); % 动态调整Y轴，忽略极端离群值