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
npt_fixed = 16;
num_trials = 100; % 每个姿态的重复实验次数

% 【修改1】: 定义要测试的噪声水平数组
noise_levels_to_test = [0.1, 0.2, 0.5, 1, 2, 3, 4, 5];
num_noise_levels = length(noise_levels_to_test);

% --- 定义偏航角范围 ---
true_yaw_angles_deg = -30:2:30;
num_yaw_angles = length(true_yaw_angles_deg);

% --- 定义固定的相机与世界坐标系的平移关系 ---
D_cam = 3000;
t_gt_fixed = [0; 0; D_cam];

% --- 定义方法列表 ---
% 为了绘图比较，我重新启用EPnP_GN和SRPnP1两种方法
method_names      = {'SRPnP1'};
method_f_handles  = {@SRPnP1};
num_methods = length(method_names);

% --- 绘图样式 ---
marker_styles = {'-o', '-x', '-d', '-^', '-s', '-*'};
color_codes   = {'r', 'g', 'b', 'c', 'm', [1, 0.502, 0]};

% 【修改2】: 重新设计结果存储结构
% 每行代表一个方法，每列代表一个噪声水平
results.all_mean_errors = zeros(num_methods, num_noise_levels);
results.all_maes        = zeros(num_methods, num_noise_levels);
results.all_stds        = zeros(num_methods, num_noise_levels);

% 【重要修正】: 3D模型点应该在所有实验开始前生成一次，并保持不变
XXw_model = [xrand(1,npt_fixed,[-150 150]); xrand(1,npt_fixed,[-150 150]); xrand(1,npt_fixed,[0 100])];
f_cam = 7060;


% =========================================================================
% --- 【修改3】: 引入新的最外层循环，遍历所有噪声水平 ---
% =========================================================================
for idx_noise = 1:num_noise_levels
    noise_level = noise_levels_to_test(idx_noise);
    fprintf('\n\n========================================================\n');
    fprintf('=== TESTING NOISE LEVEL: %.2f pixels ===\n', noise_level);
    fprintf('========================================================\n');

    % 为当前噪声水平下的所有误差创建一个临时存储单元
    all_errors_for_this_noise_level = cell(1, num_methods);

    % --- 内层循环：遍历不同的真实偏航角 ---
    for idx_yaw = 1:num_yaw_angles
        yaw_angle_gt_deg = true_yaw_angles_deg(idx_yaw);
        yaw_angle_gt_rad = deg2rad(yaw_angle_gt_deg);
        
        fprintf('Testing Yaw Angle = %.1f degrees...\n', yaw_angle_gt_deg);

        R_gt_current = [cos(yaw_angle_gt_rad),  0, sin(yaw_angle_gt_rad);
                        0,                      1, 0;
                        -sin(yaw_angle_gt_rad), 0, cos(yaw_angle_gt_rad)];
        t_gt_current = t_gt_fixed;

        % --- 更内层循环：遍历所有方法 ---
        for k_method = 1:num_methods
            current_method_name = method_names{k_method};
            current_method_f = method_f_handles{k_method};
            
            % 收集当前偏航角下的所有有效误差
            valid_errors_for_current_yaw = [];

            % --- 最内层循环：重复实验 ---
            for j_trial = 1:num_trials
                Xc = R_gt_current * XXw_model + repmat(t_gt_current, 1, npt_fixed);
                if any(Xc(3,:) <= 1e-3), continue; end

                xx_ideal = [Xc(1,:)./Xc(3,:); Xc(2,:)./Xc(3,:)] * f_cam;
                xx_noisy_pixels = xx_ideal + randn(2, npt_fixed) * noise_level;
                xx_normalized_noisy = xx_noisy_pixels ./ f_cam;
                
                R_est = NaN(3,3); t_est = NaN(3,1);
                try
                    [R_est_all, t_est_all] = current_method_f(XXw_model, xx_normalized_noisy);
                    if ~isempty(t_est_all)
                        min_pose_err = inf;
                        for sol_idx = 1:size(t_est_all,2)
                            pose_err = cal_pose_err([R_est_all(:,:,sol_idx) t_est_all(:,sol_idx)], [R_gt_current t_gt_current]);
                            if sum(pose_err) < min_pose_err
                                min_pose_err = sum(pose_err);
                                R_est = R_est_all(:,:,sol_idx);
                            end
                        end
                    end
                catch ME
                end

                if ~all(isnan(R_est(:)))
                    yaw_angle_est_rad = atan2(R_est(1,3), R_est(3,3));
                    yaw_angle_est_deg = rad2deg(yaw_angle_est_rad);
                    yaw_error = yaw_angle_est_deg - yaw_angle_gt_deg;
                    if yaw_error > 180, yaw_error = yaw_error - 360; end
                    if yaw_error < -180, yaw_error = yaw_error + 360; end
                    valid_errors_for_current_yaw = [valid_errors_for_current_yaw, yaw_error];
                end
            end % j_trial loop
            
            % 将当前偏航角下收集到的误差，追加到对应方法的总误差列表中
            all_errors_for_this_noise_level{k_method} = [all_errors_for_this_noise_level{k_method}, valid_errors_for_current_yaw];

        end % k_method loop
    end % idx_yaw loop

    % 【修改4】: 在当前噪声水平的所有实验结束后，计算并存储最终统计数据
    fprintf('\n--- Summary for Noise Level %.2f pixels ---\n', noise_level);
    for k_method = 1:num_methods
        all_errors = all_errors_for_this_noise_level{k_method};
        if ~isempty(all_errors)
            results.all_mean_errors(k_method, idx_noise) = mean(all_errors);
            results.all_maes(k_method, idx_noise)        = mean(abs(all_errors));
            results.all_stds(k_method, idx_noise)        = std(all_errors);
            
            fprintf('  Method: %-10s -> MeanErr: %+7.4f, MAE: %7.4f, Std: %7.4f (degrees)\n', ...
                method_names{k_method}, ...
                results.all_mean_errors(k_method, idx_noise), ...
                results.all_maes(k_method, idx_noise), ...
                results.all_stds(k_method, idx_noise));
        else
            results.all_mean_errors(k_method, idx_noise) = NaN;
            results.all_maes(k_method, idx_noise)        = NaN;
            results.all_stds(k_method, idx_noise)        = NaN;
        end
    end
end % idx_noise loop


% =========================================================================
% --- 【修改5】: 结果可视化 ---
% =========================================================================

% --- 图1: 平均误差 (Bias) vs. 噪声水平 ---
figure('Name', 'Mean Error (Bias) vs. Noise Level', 'color', 'w');
hold on;
for k_method = 1:num_methods
    plot(noise_levels_to_test, results.all_mean_errors(k_method, :), ...
         marker_styles{k_method}, 'Color', color_codes{k_method}, 'LineWidth', 1.5, ...
         'DisplayName', method_names{k_method});
end
hold off;
xlabel('Image Noise Level (pixels)');
ylabel('Mean Yaw Angle Error (degrees)');
title('Accuracy (Bias) vs. Noise Level');
legend('show', 'Location', 'best');
grid on;
ax = gca; ax.XGrid = 'on'; ax.YGrid = 'on';
plot(get(gca,'xlim'), [0 0], 'k--'); % Add a zero-error line for reference


% --- 图2: 平均绝对误差 (MAE) vs. 噪声水平 ---
figure('Name', 'Mean Absolute Error (MAE) vs. Noise Level', 'color', 'w');
hold on;
for k_method = 1:num_methods
    plot(noise_levels_to_test, results.all_maes(k_method, :), ...
         marker_styles{k_method}, 'Color', color_codes{k_method}, 'LineWidth', 1.5, ...
         'DisplayName', method_names{k_method});
end
hold off;
xlabel('Image Noise Level (pixels)');
ylabel('Mean Absolute Yaw Angle Error (degrees)');
title('Overall Error Magnitude vs. Noise Level');
legend('show', 'Location', 'best');
grid on;
ax = gca; ax.XGrid = 'on'; ax.YGrid = 'on';
ylim(gca, [0, max(results.all_maes(:)) * 1.1 + 0.1]);


% --- 图3: 误差标准差 (Std Dev) vs. 噪声水平 ---
figure('Name', 'Error Standard Deviation vs. Noise Level', 'color', 'w');
hold on;
for k_method = 1:num_methods
    plot(noise_levels_to_test, results.all_stds(k_method, :), ...
         marker_styles{k_method}, 'Color', color_codes{k_method}, 'LineWidth', 1.5, ...
         'DisplayName', method_names{k_method});
end
hold off;
xlabel('Image Noise Level (pixels)');
ylabel('Standard Deviation of Yaw Angle Error (degrees)');
title('Stability / Consistency vs. Noise Level');
legend('show', 'Location', 'best');
grid on;
ax = gca; ax.XGrid = 'on'; ax.YGrid = 'on';
ylim(gca, [0, max(results.all_stds(:)) * 1.1 + 0.1]);