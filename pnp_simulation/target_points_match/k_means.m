% 文件名: k_means_robust.m
close all; clc; clear;

addpath target_points_match;
addpath SRPnP;

% --- 1. 准备工作 ---
XXw = define_target_A(true);
image_size = [1080, 1920];
camera_params = cameraParameters('IntrinsicMatrix', [1600 0 0; 0 1600 0; 960 540 1], 'ImageSize', image_size);

% --- 2. 模拟场景 ---
max_angle_deg = 45;
rand_angles_rad = deg2rad((rand(1,3) - 0.5) * 2 * max_angle_deg);
R_gt = eul2rotm(rand_angles_rad, 'ZYX');
t_gt = [ 0; 0; 1500 ];
pose_gt = rigid3d(R_gt, t_gt');

pts_2d_ideal = worldToImage(camera_params, pose_gt.Rotation, pose_gt.Translation, XXw);


noise_level = 1.0;
detected_pts = pts_2d_ideal + randn(size(pts_2d_ideal)) * noise_level;

% detected_pts = pts_2d_ideal_shuffle;






% --- 3. 完整匹配流程 ---
fprintf('开始鲁棒匹配流程...\n');
tic;

% 3.1: 聚类
[cluster_idx, ~] = kmeans(detected_pts, 3, 'Replicates', 5);

% 3.2: 分割点集
original_indices = 1:16;
indices_a = original_indices(cluster_idx == find(histcounts(cluster_idx,3)==9,1));
indices_b = original_indices(cluster_idx == find(histcounts(cluster_idx,3)==3,1));
indices_c = original_indices(cluster_idx == find(histcounts(cluster_idx,3)==4,1));

if isempty(indices_a) || isempty(indices_b) || isempty(indices_c)
    error('聚类失败!');
end

pts_a = detected_pts(indices_a, :);
pts_b = detected_pts(indices_b, :);
pts_c = detected_pts(indices_c, :);
fprintf('聚类成功。\n');

% 3.3: 鲁棒的内部ID匹配
matched_2d_pts = zeros(16, 2);

% 匹配c部分 (锚点)
ids_c_model = 13:16;
pts_c_model = XXw(ids_c_model,:);
ordered_indices_c = match_internal_by_geometry(pts_c, pts_c_model);
matched_2d_pts(ids_c_model, :) = pts_c(ordered_indices_c, :);

% 匹配b部分
ids_b_model = 10:12;
pts_b_model = XXw(ids_b_model,:);
ordered_indices_b = match_internal_by_geometry(pts_b, pts_b_model);
matched_2d_pts(ids_b_model, :) = pts_b(ordered_indices_b, :);

% 匹配a部分
ids_a_model = 1:9;
pts_a_model = XXw(ids_a_model,:);
ordered_indices_a = match_internal_by_geometry(pts_a, pts_a_model);
matched_2d_pts(ids_a_model, :) = pts_a(ordered_indices_a, :);

fprintf('已完成三部分的鲁棒内部匹配。\n');

% =========================================================================
% --- 匹配结果可视化 ---
% =========================================================================
figure('Name', '匹配结果：', 'Color', 'w');
imshow(ones(image_size) * 0.1, 'Border', 'tight');
hold on;
grid on;

% 绘制所有检测点作为背景
plot(detected_pts(:,1), detected_pts(:,2), '.', 'Color', [0.6 0.6 0.6], 'MarkerSize', 15, 'DisplayName', '所有检测点');

% 高亮显示并标注已匹配的b和c部分
ids_to_show = [ids_a_model, ids_b_model, ids_c_model];
colors = jet(length(ids_to_show)); % 为这7个点生成不同的颜色

for i = 1:length(ids_to_show)
    current_id = ids_to_show(i);
    current_pt = matched_2d_pts(current_id, :);
    
    plot(current_pt(1), current_pt(2), 'o', ...
        'MarkerEdgeColor', 'w', 'MarkerFaceColor', colors(i,:), ...
        'MarkerSize', 14, 'LineWidth', 2);
    
    text(current_pt(1) + 10, current_pt(2), num2str(current_id), ...
        'Color', 'white', 'FontSize', 12, 'FontWeight', 'bold');
end
title('中间步骤：已匹配的b和c部分 (共7个点)');
legend({'所有检测点'}, 'Location', 'best');
hold off;


% ordered_pts = matched_2d_pts; 
% K = camera_params.IntrinsicMatrix';
% fx = K(1,1); fy = K(2,2); cx = K(1,3); cy = K(2,3);
% pts_shifted = bsxfun(@minus, ordered_pts, [cx, cy]);
% ordered_pts_normalized = bsxfun(@rdivide, pts_shifted, [fx, fy]);
% fprintf('归一化完成。\n');
% disp(ordered_pts_normalized);


% 3.4: 计算对应位姿
XXw = XXw';
ordered_pts_normalized = ordered_pts_normalized';
[Rotation, Translation] = SRPnP1(XXw, ordered_pts_normalized);

ordered_pts = matched_2d_pts; 

% --- 4. 结果分析与最终可视化 ---
% fprintf('\n匹配成功！\n');
% ... (后续的误差计算和最终可视化代码保持不变) ...
% reprojection_errors = pose_est.ReprojectionErrors;
% fprintf('平均重投影误差: %.4f 像素\n', mean(reprojection_errors(:)));

R_err = rad2deg(acos((trace(R_gt' * Rotation) - 1) / 2));
t_err = norm(t_gt - Translation');
fprintf('旋转误差: %.4f 度\n', R_err);
fprintf('平移误差: %.4f mm\n\n', t_err);

figure('Name', '鲁棒匹配结果', 'Color', 'w');
imshow(ones(image_size) * 0.9);
hold on;
plot(detected_pts(:,1), detected_pts(:,2), '.', 'Color', [0.5 0.5 0.5]);
colors_final = jet(16);
for i=1:16
    plot(ordered_pts(i,1), ordered_pts(i,2), 'o', ...
        'MarkerEdgeColor', 'k', 'MarkerFaceColor', colors_final(i,:), ...
        'MarkerSize', 10, 'LineWidth', 1.5);
    text(ordered_pts(i,1)+8, ordered_pts(i,2), num2str(i), ...
        'Color', 'white', 'FontSize', 10, 'FontWeight', 'bold');
end
title(sprintf('完整匹配结果 (R_{err}: %.2f°, t_{err}: %.2f mm)', R_err, t_err));
hold off;


%% --- 辅助函数 ---
function ordered_indices = match_internal_by_geometry(pts_2d_group, pts_3d_group)
    num_internal_pts = size(pts_2d_group, 1);
    d_sq_3d_vec = pdist(pts_3d_group, 'squaredeuclidean');
    d_sq_3d_vec = sort(d_sq_3d_vec);
    ratios_3d = d_sq_3d_vec(1:end-1) / d_sq_3d_vec(end);
    
    possible_perms = perms(1:num_internal_pts);
    min_ratio_diff = inf;
    best_perm = [];
    
    for i = 1:size(possible_perms, 1)
        current_perm = possible_perms(i, :);
        permuted_pts_2d = pts_2d_group(current_perm, :);
        d_sq_2d_vec = pdist(permuted_pts_2d, 'squaredeuclidean');
        d_sq_2d_vec = sort(d_sq_2d_vec);
        if d_sq_2d_vec(end) < 1e-6, continue; end
        ratios_2d = d_sq_2d_vec(1:end-1) / d_sq_2d_vec(end);
        ratio_diff = norm(ratios_2d - ratios_3d);
        if ratio_diff < min_ratio_diff
            min_ratio_diff = ratio_diff;
            best_perm = current_perm;
        end
    end
    [~, ordered_indices] = sort(best_perm);
end