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
npt_fixed = 24;      % <<--- 固定一个点数进行测试
num_trials = 30;    % 对于每个俯仰角，重复实验的次数 (减少次数以加快测试)
noise_level = 1;     % 图像噪声水平 (像素)

% --- 定义俯仰角范围 ---
true_pitch_angles_deg = -30:2:30; % -30° to 30°, step 2°
num_pitch_angles = length(true_pitch_angles_deg);

% --- 定义固定的相机与世界坐标系的平移关系 ---
D_cam = 3000;
t_gt_fixed = [0; 0; D_cam];

% --- 定义方法列表 ---
method_names      = {'EPnP_GN', 'SRPnP1', 'ASPnP'};
method_f_handles  = {@EPnP_GN, @SRPnP1, @ASPnP};
marker_styles     = {'x', 'o', 'd', '^', 's', '*'};
color_codes       = {'r','g','b','c','m',[1,0.502,0]};
markerface_colors = {'r','n','n','n','m',[1,0.502,0]};
line_styles       = {'-','-','-','-','-','-'};

% --- 初始化存储结果的结构体 ---
% 每个方法一个结构体，内部存储每个真实俯仰角下的误差数据
results = struct();
for k_method = 1:length(method_names)
    results.(method_names{k_method}).pitch_errors_deg = cell(1, num_pitch_angles);
    results.(method_names{k_method}).mean_pitch_error = zeros(1, num_pitch_angles);
    results.(method_names{k_method}).std_pitch_error_per_angle = zeros(1, num_pitch_angles);
    results.(method_names{k_method}).all_errors_for_overall_std = [];
end

% 选择点云分布（平面或一般情况）
% 平面情况
% XXw_model = [xrand(2,npt_fixed,[-75 75]); zeros(1,npt_fixed)];
% 一般情况
XXw_model= [xrand(1,npt_fixed,[-150 150]); xrand(1,npt_fixed,[-150 150]); xrand(1,npt_fixed,[0 100])];

f_cam = 7060;

% --- 外层循环：遍历不同的真实俯仰角 ---
for idx_pitch = 1:num_pitch_angles
    pitch_angle_gt_deg = true_pitch_angles_deg(idx_pitch);
    pitch_angle_gt_rad = deg2rad(pitch_angle_gt_deg);
    
    fprintf('Testing PITCH ANGLE = %.1f degrees (npt = %d)\n', pitch_angle_gt_deg, npt_fixed);

    % 【关键修改 1】: 生成俯仰角对应的旋转矩阵 R_gt (绕 X 轴旋转)
    R_gt_current = [1, 0,                           0;
                    0, cos(pitch_angle_gt_rad), -sin(pitch_angle_gt_rad);
                    0, sin(pitch_angle_gt_rad),  cos(pitch_angle_gt_rad)];
    
    t_gt_current = t_gt_fixed;

    for k_method = 1:length(method_names)
        current_method_name = method_names{k_method};
        current_method_f = method_f_handles{k_method};
        temp_pitch_errors_for_current_angle = NaN(1, num_trials); % 存储当前俯仰角下的num_trials次误差
        num_successful_trials = 0;

        % --- 内层循环：重复实验 ---
        for j_trial = 1:num_trials
            
            Xc = R_gt_current * XXw_model + repmat(t_gt_current,1,npt_fixed);
            
            if any(Xc(3,:) <= 1e-3)
                 continue;
            end

            xx_ideal = [Xc(1,:)./Xc(3,:); Xc(2,:)./Xc(3,:)] * f_cam;
            xx_noisy_pixels = xx_ideal + randn(2,npt_fixed) * noise_level;
            diff_abs = abs(xx_ideal - xx_noisy_pixels);
            xx_normalized_noisy = xx_noisy_pixels ./ f_cam;
            
            R_est = NaN(3,3);
            t_est = NaN(3,1);

            try
                [R_est_all_solutions, t_est_all_solutions] = current_method_f(XXw_model, xx_normalized_noisy);
                
                if isempty(t_est_all_solutions) || size(t_est_all_solutions,2) < 1
                    % No solution
                else
                    min_pose_err_sum = inf;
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
            end

            if ~all(isnan(R_est(:))) % 如果PnP成功
                % 【关键修改 2】: 从 R_est 中提取俯仰角 (绕X轴)
                % 对于标准的 Rx(alpha) 旋转矩阵:
                % R(3,2) = sin(alpha)
                % R(2,2) = cos(alpha)
                % 因此，alpha = atan2(R(3,2), R(2,2))
                pitch_angle_est_rad = atan2(R_est(3,2), R_est(2,2));
                
                pitch_angle_est_deg = rad2deg(pitch_angle_est_rad);
                
                % 计算俯仰角误差
                pitch_error_current_trial = pitch_angle_est_deg - pitch_angle_gt_deg;
                
                % 角度误差归一化到 [-180, 180]
                if pitch_error_current_trial > 180
                    pitch_error_current_trial = pitch_error_current_trial - 360;
                elseif pitch_error_current_trial < -180
                    pitch_error_current_trial = pitch_error_current_trial + 360;
                end
                
                temp_pitch_errors_for_current_angle(j_trial) = pitch_error_current_trial;
                num_successful_trials = num_successful_trials + 1;
            end
        end % j_trial loop
        
        valid_errors = temp_pitch_errors_for_current_angle(~isnan(temp_pitch_errors_for_current_angle));
        if ~isempty(valid_errors)
            results.(current_method_name).pitch_errors_deg{idx_pitch} = valid_errors;
            results.(current_method_name).mean_pitch_error(idx_pitch) = mean(valid_errors);
            results.(current_method_name).std_pitch_error_per_angle(idx_pitch) = std(valid_errors);
            results.(current_method_name).all_errors_for_overall_std = ...
                [results.(current_method_name).all_errors_for_overall_std, valid_errors];
        else
            results.(current_method_name).pitch_errors_deg{idx_pitch} = [];
            results.(current_method_name).mean_pitch_error(idx_pitch) = NaN;
            results.(current_method_name).std_pitch_error_per_angle(idx_pitch) = NaN;
        end
        fprintf('  Method %s: %d successful trials. Mean Pitch Err: %.3f deg, StdDev Pitch Err: %.3f deg\n', ...
            current_method_name, num_successful_trials, ...
            results.(current_method_name).mean_pitch_error(idx_pitch), ...
            results.(current_method_name).std_pitch_error_per_angle(idx_pitch));

    end % k_method loop
end % idx_pitch loop

% --- 计算每个方法总的俯仰角误差标准差 ---
fprintf('\nOverall Standard Deviation of Pitch Angle Errors (across all pitches and trials):\n');
for k_method = 1:length(method_names)
    method_name = method_names{k_method};
    if ~isempty(results.(method_name).all_errors_for_overall_std)
        overall_std = std(results.(method_name).all_errors_for_overall_std);
        fprintf('  %s: %.4f degrees\n', method_name, overall_std);
        results.(method_name).overall_std_pitch_error = overall_std;
    else
        fprintf('  %s: No valid data for overall std.\n', method_name);
        results.(method_name).overall_std_pitch_error = NaN;
    end
end

% --- 结果可视化 ---
figure('Name', sprintf('Pitch Angle Error vs. True Pitch Angle (npt=%d, noise=%.1fpx)', npt_fixed, noise_level), 'color', 'w');
hold on;
colors_plot_ext = {'r','g','b','c','m',[1,0.502,0], [0.5 0.5 0.5], [0.2 0.8 0.2]};
markers_plot_ext = {'x', 'o', 'd', '^', 's', '*', 'p', 'h'};

for k_method = 1:length(method_names)
    method_name = method_names{k_method};
    plot(true_pitch_angles_deg, results.(method_name).mean_pitch_error, ...
         'Marker', markers_plot_ext{k_method}, ...
         'Color', colors_plot_ext{k_method}, ...
         'LineWidth', 1.5, ...
         'DisplayName', [method_name, ' (Mean Err)']);
end

xlabel('True Pitch Angle (degrees)');
ylabel('Pitch Angle Error (estimated - true) (degrees)');
title(sprintf('PnP Pitch Angle Estimation Error (npt=%d, noise=%.1fpx)', npt_fixed, noise_level));
legend('show', 'Location', 'bestoutside');
grid on;
ax = gca;
ax.XTick = -30:10:30;
ylim([-5 5]); % 根据实际误差调整Y轴范围
hold off;