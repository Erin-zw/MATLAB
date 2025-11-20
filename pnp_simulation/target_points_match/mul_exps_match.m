% SCRIPT: test_matching_stability.m
%
%   该脚本通过蒙特卡洛模拟来测试 match_target_points 函数的稳定性和精度。
%   它会多次生成随机位姿和噪声，调用匹配和PnP求解，并统计最终的位姿误差。
%

close all; clc; clear;

% --- 1. 实验参数设置 ---
num_experiments = 1000;       % 蒙特卡洛实验的总次数
noise_level = 0.1;          % 图像噪声的标准差 (像素)
do_visualization_each_step = false; % 是否在每次匹配时都显示匹配图 (建议设为false)

% --- 2. 初始化 ---
% 3D模型和相机参数
XXw = define_target_A();
camera_params = cameraParameters('IntrinsicMatrix', [1600 0 0; 0 1600 0; 960 540 1]);
K = camera_params.IntrinsicMatrix';

% 用于存储每次实验结果的数组
rotation_errors = zeros(num_experiments, 1);
translation_errors = zeros(num_experiments, 1);
match_success_count = 0; % 统计匹配成功的次数

fprintf('开始进行 %d 次蒙特卡洛稳定性测试...\n', num_experiments);
fprintf('噪声水平: %.2f 像素\n', noise_level);
fprintf('------------------------------------------\n');

% --- 3. 蒙特卡洛主循环 ---
for i = 1:num_experiments
    
    % --- 3.1. 生成随机场景 ---
    max_angle_deg = 25; % 可以适当增大角度范围
    rand_angles_rad = deg2rad((rand(1,3) - 0.5) * 2 * max_angle_deg);
    R_gt_w2c = eul2rotm(rand_angles_rad, 'ZYX');
    t_gt_w2c = [ (rand-0.5)*125; (rand-0.5)*125; 1000 + rand*125 ];
    
    pose_gt = rigid3d(R_gt_w2c, t_gt_w2c');
    pts_2d_ideal = worldToImage(camera_params, pose_gt.Rotation, pose_gt.Translation, XXw);
    
    % 添加噪声
    detected_pts = pts_2d_ideal + randn(size(pts_2d_ideal)) * noise_level;

    % 打乱点序
    num_pts = size(detected_pts, 1);
    random_indices = randperm(num_pts);
    detected_pts_shuffled = detected_pts(random_indices, :);
    
    % --- 3.2. 调用匹配函数 ---
    [ordered_points, success, message] = match_points(detected_pts_shuffled, do_visualization_each_step);
    
    % --- 3.3. PnP求解和误差计算 ---
    if success
        match_success_count = match_success_count + 1;
        
        % 归一化坐标
        normalized_pts = [(ordered_points(:,1) - K(1,3)) / K(1,1), ...
                          (ordered_points(:,2) - K(2,3)) / K(2,2)];
        
        % PnP求解 (得到 c2w 位姿)
        [R_est_c2w, t_est_c2w] = SRPnP1(XXw', normalized_pts');
        
        % 转换为 w2c 位姿以进行比较
        R_est_w2c = R_est_c2w';
        t_est_w2c = t_est_c2w;
        
        % 计算误差
        err = cal_pose_err([R_gt_w2c, t_gt_w2c], [R_est_w2c, t_est_w2c]);
        
        % 存储误差
        rotation_errors(match_success_count) = err(1);
        translation_errors(match_success_count) = err(2);
    else
        % 如果匹配失败，可以在这里打印信息
        fprintf('第 %d 次实验匹配失败: %s\n', i, message);
    end
    
    % 打印进度
    if mod(i, 50) == 0
        fprintf('已完成 %d / %d 次实验...\n', i, num_experiments);
    end
end

fprintf('------------------------------------------\n');
fprintf('所有实验完成。\n');

% 剔除匹配失败的实验数据（如果存在）
rotation_errors = rotation_errors(1:match_success_count);
translation_errors = translation_errors(1:match_success_count);

% --- 4. 结果统计与分析 ---
if match_success_count > 0
    fprintf('\n--- 稳定性测试结果统计 ---\n');
    fprintf('成功匹配率: %.2f%% (%d / %d)\n', ...
        (match_success_count/num_experiments)*100, match_success_count, num_experiments);
    
    fprintf('\n旋转误差 (degrees):\n');
    fprintf('  - 均值 (Mean):   %.4f\n', mean(rotation_errors));
    fprintf('  - 标准差 (Std):  %.4f\n', std(rotation_errors));
    fprintf('  - 中位数 (Median): %.4f\n', median(rotation_errors));
    fprintf('  - 最大值 (Max):    %.4f\n', max(rotation_errors));

    fprintf('\n平移误差 (mm):\n');
    fprintf('  - 均值 (Mean):   %.4f\n', mean(translation_errors));
    fprintf('  - 标准差 (Std):  %.4f\n', std(translation_errors));
    fprintf('  - 中位数 (Median): %.4f\n', median(translation_errors));
    fprintf('  - 最大值 (Max):    %.4f\n', max(translation_errors));
else
    fprintf('\n所有实验均匹配失败，无法进行统计分析。\n');
    return;
end


% --- 5. 结果可视化 ---
figure('Name', 'Pose Error Stability Test', 'Position', [100, 100, 1200, 500]);

% 绘制旋转误差
subplot(1, 2, 1);
plot(1:match_success_count, rotation_errors, 'b.', 'MarkerSize', 8);
hold on;
line([1, match_success_count], [mean(rotation_errors), mean(rotation_errors)], 'Color', 'r', 'LineWidth', 2);
title(sprintf('Rotation Error (Noise = %.1f px)', noise_level));
xlabel('Experiment Number');
ylabel('Rotation Error (degrees)');
legend('Each Trial', sprintf('Mean: %.4f', mean(rotation_errors)), 'Location', 'best');
grid on;

% 绘制平移误差
subplot(1, 2, 2);
plot(1:match_success_count, translation_errors, 'b.', 'MarkerSize', 8);
hold on;
line([1, match_success_count], [mean(translation_errors), mean(translation_errors)], 'Color', 'r', 'LineWidth', 2);
title(sprintf('Translation Error (Noise = %.1f px)', noise_level));
xlabel('Experiment Number');
ylabel('Translation Error (mm)');
legend('Each Trial', sprintf('Mean: %.4f', mean(translation_errors)), 'Location', 'best');
grid on;

% 也可以使用直方图来观察误差分布
figure('Name', 'Pose Error Distribution', 'Position', [150, 150, 1200, 500]);
subplot(1, 2, 1);
histogram(rotation_errors, 30); % 30个bin
title('Distribution of Rotation Errors');
xlabel('Rotation Error (degrees)');
ylabel('Frequency');
grid on;

subplot(1, 2, 2);
histogram(translation_errors, 30);
title('Distribution of Translation Errors');
xlabel('Translation Error (mm)');
ylabel('Frequency');
grid on;