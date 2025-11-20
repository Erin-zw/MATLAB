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
warning off;

% --- 实验参数 ---
npt_fixed = 16;      % <<--- 固定一个点数进行测试
num_trials = 1000;    % 对于每个偏航角，重复实验的次数 (减少次数以加快测试)
noise_level = 0.1;     % 图像高斯噪声标准差

% --- 定义偏航角范围 ---
true_yaw_angles_deg = -30:2:30; % -30° to 30°, step 2°
% true_yaw_angles_deg = -60:2:-30; % -30° to 30°, step 2°
num_yaw_angles = length(true_yaw_angles_deg);

% --- 定义固定的相机与世界坐标系的平移关系 ---
D_cam = 3000;
t_gt_fixed = [0; 0; D_cam];

% --- 定义方法列表 ---
method_names      = {'LHM', 'EPnP_GN', 'RPnP', 'DLS', 'OPnP','SRPnP1'};
method_f_handles  = {@LHM, @EPnP_GN, @RPnP, @dls_pnp_all,@OPnP,@SRPnP1};
method_names      = {'EPnP_GN', 'SRPnP1'};
method_f_handles  = {@EPnP_GN, @SRPnP1};
method_names      = {'SRPnP1'};
method_f_handles  = {@SRPnP1};
% 确保样式数组的长度与方法数量一致
marker_styles     = {'x', 'o', 'd', '^', 's', '*'}; % 从原始脚本或自定义
color_codes       = {'r','g','b','c','m',[1,0.502,0]}; % 从原始脚本或自定义
markerface_colors = {'r','n','n','n','m',[1,0.502,0]}; % 'n' for none, or specify colors
line_styles       = {'-','-','-','-','-','-'};

% --- 初始化存储结果的结构体 ---
% 每个方法一个结构体，内部存储每个真实偏航角下的误差数据
results = struct();
for k_method = 1:length(method_names)
    results.(method_names{k_method}).yaw_errors_deg = cell(1, num_yaw_angles);
    results.(method_names{k_method}).mean_yaw_error = zeros(1, num_yaw_angles);
    results.(method_names{k_method}).std_yaw_error_per_angle = zeros(1, num_yaw_angles);
    results.(method_names{k_method}).all_errors_for_overall_std = [];
end

% 平面情况
XXw_model = [xrand(2,npt_fixed,[-75 75]); zeros(1,npt_fixed)];

% 一般情况
XXw_model= [xrand(1,npt_fixed,[-150 150]); xrand(1,npt_fixed,[-150 150]); xrand(1,npt_fixed,[0 100])];

f_cam = 7060;

% --- 外层循环：遍历不同的真实偏航角 ---
for idx_yaw = 1:num_yaw_angles
    yaw_angle_gt_deg = true_yaw_angles_deg(idx_yaw);
    yaw_angle_gt_rad = deg2rad(yaw_angle_gt_deg);
    
    fprintf('Testing YAW ANGLE = %.1f degrees (npt = %d)\n', yaw_angle_gt_deg, npt_fixed);

    % 一般情况
    XXw_model= [xrand(1,npt_fixed,[-150 150]); xrand(1,npt_fixed,[-150 150]); xrand(1,npt_fixed,[0 100])];

    % 当前真实偏航角对应的旋转矩阵 R_gt (物体在世界中的旋转，或相机相对于此的旋转)
    R_gt_current = [cos(yaw_angle_gt_rad),  0, sin(yaw_angle_gt_rad);
                    0,                      1, 0;
                    -sin(yaw_angle_gt_rad), 0, cos(yaw_angle_gt_rad)];
    
    t_gt_current = t_gt_fixed;

    for k_method = 1:length(method_names)
        current_method_name = method_names{k_method};
        current_method_f = method_f_handles{k_method};
        temp_yaw_errors_for_current_angle = NaN(1, num_trials); % 存储当前偏航角下的num_trials次误差
        num_successful_trials = 0;

        % --- 内层循环：重复实验 ---
        for j_trial = 1:num_trials
            
            Xc = R_gt_current * XXw_model + repmat(t_gt_current,1,npt_fixed);
            
            % 检查是否有Zc <= 0 的点，如果有，则重新生成姿态或点云，避免投影问题
            if any(Xc(3,:) <= 1e-3) % 避免除以零或非常小的值
                 % fprintf('Warning: Points behind or too close to camera in trial %d for yaw %.1f. Skipping trial.\n', j_trial, yaw_angle_gt_deg);
                 continue; % 跳过这个有问题的试验
            end

            xx_ideal = [Xc(1,:)./Xc(3,:); Xc(2,:)./Xc(3,:)] * f_cam;
            xx_noisy_pixels = xx_ideal + randn(2,npt_fixed) * noise_level;
            diff_abs = abs(xx_ideal - xx_noisy_pixels);
            xx_normalized_noisy = xx_noisy_pixels ./ f_cam;
            
            R_est = NaN(3,3); % 初始化以防PnP失败
            t_est = NaN(3,1);

            try
                [R_est_all_solutions, t_est_all_solutions] = current_method_f(XXw_model, xx_normalized_noisy);
                
                if isempty(t_est_all_solutions) || size(t_est_all_solutions,2) < 1
                    % No solution from PnP
                else
                    min_pose_err_sum = inf;
                    % 选择与真实位姿最接近的解（如果PnP返回多个）
                    % 这一步对于精确评估“偏航角提取”很重要，因为如果PnP本身误差大，提取的角也会不准
                    for sol_idx = 1:size(t_est_all_solutions,2)
                        if size(R_est_all_solutions,3) >= sol_idx
                            R_sol = R_est_all_solutions(:,:,sol_idx);
                            t_sol = t_est_all_solutions(:,sol_idx);
                            pose_error_vec = cal_pose_err([R_sol t_sol], [R_gt_current t_gt_current]);
                            if sum(pose_error_vec) < min_pose_err_sum
                                min_pose_err_sum = sum(pose_error_vec);
                                R_est = R_sol;
                                t_est = t_sol;
                            end
                        end
                    end
                end
            catch ME
                % PnP 内部错误
                % fprintf('    Solver %s: internal error in trial %d! Msg: %s\n', current_method_name, j_trial, ME.message);
            end

            if ~all(isnan(R_est(:))) % 如果PnP成功并选定了最佳解
                % 从 R_est 中提取偏航角 (绕Y轴)
                % R_est(1,3) = sin(yaw_est)
                % R_est(1,1) = cos(yaw_est)
                % 或者 R_est(3,3) = cos(yaw_est), R_est(1,3)=sin(yaw_est) -> yaw = atan2(R_est(1,3), R_est(3,3))
                % 或者 R_est(3,1) = -sin(yaw_est), R_est(1,1)=cos(yaw_est) -> yaw = atan2(-R_est(3,1), R_est(1,1))

                % 假设 R_est 是 [c 0 s; 0 1 0; -s 0 c] 形式，或者接近这种形式
                % yaw_angle_est_rad = atan2(R_est(1,3), R_est(1,1)); % 更鲁棒的可能是用 R(1,3) 和 R(3,3) 或 R(1,1)
                                                                    % 如果是标准的Ry(beta)
                                                                    % R(1,3) = sin(beta), R(3,3)=cos(beta)
                yaw_angle_est_rad = atan2(R_est(1,3), R_est(3,3)); % 对应Ry矩阵
                
                yaw_angle_est_deg = rad2deg(yaw_angle_est_rad);
                
                % 计算偏航角误差
                yaw_error_current_trial = yaw_angle_est_deg - yaw_angle_gt_deg;
                
                % 角度误差可能需要归一化到 [-180, 180] 区间，以处理周期性
                % 例如，如果 gt=170, est=-170, error = -340, 实际角度差是 20
                % 但对于小角度范围 -30 to 30，直接相减通常可以
                if yaw_error_current_trial > 180
                    yaw_error_current_trial = yaw_error_current_trial - 360;
                elseif yaw_error_current_trial < -180
                    yaw_error_current_trial = yaw_error_current_trial + 360;
                end
                
                temp_yaw_errors_for_current_angle(j_trial) = yaw_error_current_trial;
                num_successful_trials = num_successful_trials + 1;
            end
        end % j_trial loop
        
        % 存储当前真实偏航角下的误差统计
        valid_errors = temp_yaw_errors_for_current_angle(~isnan(temp_yaw_errors_for_current_angle));
        if ~isempty(valid_errors)
            results.(current_method_name).yaw_errors_deg{idx_yaw} = valid_errors;
            results.(current_method_name).mean_yaw_error(idx_yaw) = mean(valid_errors);
            results.(current_method_name).std_yaw_error_per_angle(idx_yaw) = std(valid_errors);
            results.(current_method_name).all_errors_for_overall_std = ...
                [results.(current_method_name).all_errors_for_overall_std, valid_errors];
        else
            results.(current_method_name).yaw_errors_deg{idx_yaw} = [];
            results.(current_method_name).mean_yaw_error(idx_yaw) = NaN;
            results.(current_method_name).std_yaw_error_per_angle(idx_yaw) = NaN;
        end
        fprintf('  Method %s: %d successful trials. Mean Yaw Err: %.3f deg, StdDev Yaw Err: %.3f deg\n', ...
            current_method_name, num_successful_trials, ...
            results.(current_method_name).mean_yaw_error(idx_yaw), ...
            results.(current_method_name).std_yaw_error_per_angle(idx_yaw));

    end % k_method loop
end % idx_yaw loop

% --- 计算并显示每个方法的总体误差统计 ---
fprintf('\n--- Overall Performance Summary (across all yaws and trials) ---\n');
for k_method = 1:length(method_names)
    method_name = method_names{k_method};
    all_errors = results.(method_name).all_errors_for_overall_std;

    if ~isempty(all_errors)
        % 【新增】计算总体平均误差
        overall_mean = mean(all_errors);
        
        % 计算平均绝对误差 (检查平均误差幅度)
        overall_mae = mean(abs(all_errors));

        % 计算总体标准差
        overall_std = std(all_errors);
        
        % 【新增】将总体平均误差存入结果结构体
        results.(method_name).overall_mean_yaw_error = overall_mean;
        results.(method_name).overall_std_yaw_error = overall_std;
        
        % 【修改】以更清晰的格式同时显示平均误差和标准差
        fprintf('Method: %s\n', method_name);
        fprintf('  Overall Mean Error (Bias)       : %+f degrees\n', overall_mean); % 使用%+f可以显示正号
        fprintf('  Overall Mean Absolute Error (MAE) : %f degrees\n', overall_mae);
        fprintf('  Overall Std Dev (Stability)     : %f degrees\n', overall_std);

    else
        fprintf('Method: %s\n', method_name);
        fprintf('  No valid data for overall statistics.\n');
        results.(method_name).overall_mean_yaw_error = NaN;
        results.(method_name).overall_std_yaw_error = NaN;
    end
end

% --- 结果可视化 ---
figure('Name', sprintf('Yaw Angle Error vs. True Yaw Angle (npt=%d, noise=%.1fpx)', npt_fixed, noise_level), 'color', 'w');
hold on;
% 确保 colors_plot 和 markers_plot 长度足够
colors_plot_ext = {'r','g','b','c','m',[1,0.502,0], [0.5 0.5 0.5], [0.2 0.8 0.2]}; % 添加更多颜色
markers_plot_ext = {'x', 'o', 'd', '^', 's', '*', 'p', 'h'}; % 添加更多标记

for k_method = 1:length(method_names)
    method_name = method_names{k_method};
    plot(true_yaw_angles_deg, results.(method_name).mean_yaw_error, ...
         'Marker', markers_plot_ext{k_method}, ...
         'Color', colors_plot_ext{k_method}, ...
         'LineWidth', 1.5, ...
         'DisplayName', [method_name, ' (Mean Err)']);
end

xlabel('True Yaw Angle (degrees)');
ylabel('Yaw Angle Error (estimated - true) (degrees)');
title(sprintf('PnP Yaw Angle Estimation Error (npt=%d, noise=%.1fpx)', npt_fixed, noise_level));
legend('show', 'Location', 'bestoutside'); % 'bestoutside' 可能更好，如果曲线多
grid on;
ax = gca;
ax.XTick = -30:10:30;
ylim([-5 5]); % 根据实际误差调整Y轴范围，以便更好地观察
hold off;