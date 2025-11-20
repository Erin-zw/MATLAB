% 文件名: k_means_robust.m
close all; clc; clear;

addpath target_points_match;
addpath SRPnP;

% --- 1. 准备工作 ---
XXw = define_target_A(false);
image_size = [1080, 1920];
npt_fixed = 16;
f_cam = 7060;
noise_level = 1;

% --- 2. 模拟场景 ---
t_gt = [0; 0; 3000];
% --- 生成一个随机的旋转矩阵 R_gt ---
max_angle_deg = 45;
rand_angles_rad = deg2rad((rand(1,3) - 0.5) * 2 * max_angle_deg);
R_gt = eul2rotm(rand_angles_rad, 'ZYX');
if det(R_gt) < 0
	R_gt(:,1) = -R_gt(:,1); % 确保是旋转矩阵而不是反射
end
Xc = R_gt * XXw' + repmat(t_gt, 1, npt_fixed);

xx_ideal = [Xc(1,:)./Xc(3,:); Xc(2,:)./Xc(3,:)] * f_cam;
xx_noisy_pixels = xx_ideal + randn(2, npt_fixed) * noise_level;
xx_normalized_noisy = xx_noisy_pixels ./ f_cam;

% --- 3. 完整匹配流程 ---
fprintf('开始鲁棒匹配流程...\n');
tic;

% 3.1: 聚类
[cluster_idx, ~] = kmeans(xx_noisy_pixels', 3, 'Replicates', 5);

% 3.2: 分割点集
original_indices = 1:16;
indices_a = original_indices(cluster_idx == find(histcounts(cluster_idx,3)==9,1));
indices_b = original_indices(cluster_idx == find(histcounts(cluster_idx,3)==3,1));
indices_c = original_indices(cluster_idx == find(histcounts(cluster_idx,3)==4,1));

if isempty(indices_a) || isempty(indices_b) || isempty(indices_c)
    error('聚类失败!');
end

detected_pts = xx_noisy_pixels';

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

figure('Name', '最终匹配结果可视化', 'Color', 'w');
imshow(ones(image_size) * 0.1, 'Border', 'tight');
hold on;
grid on;

% 绘制所有检测点作为背景 (灰色小点)
plot(detected_pts(:,1) + 1920/2, detected_pts(:,2) + 1080/2, '.', 'Color', [0.6 0.6 0.6], 'MarkerSize', 15, 'DisplayName', '所有检测点');

% 使用彩虹色图来区分每个ID
colors = jet(16);

% 高亮显示并标注已匹配的所有16个点
for i = 1:16
    current_pt = matched_2d_pts(i, :);
    
    % 绘制带颜色的圆圈
    plot(current_pt(1) + 1920/2, current_pt(2) + 1080/2, 'o', ...
        'MarkerEdgeColor', 'w', 'MarkerFaceColor', colors(i,:), ...
        'MarkerSize', 14, 'LineWidth', 2);
    
    % 在点旁边标注其匹配到的ID
    text(current_pt(1) + 1920/2 + 10, current_pt(2) + 1080/2, num2str(i), ...
        'Color', 'white', 'FontSize', 12, 'FontWeight', 'bold');
end

title(sprintf('点匹配结果'));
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
R_est = NaN(3,3);
t_est = NaN(3,1);
matched_2d_pts = matched_2d_pts' ./ f_cam;

try
    XXw = XXw';
	[R_est_all_solutions, t_est_all_solutions] = SRPnP1(XXw, matched_2d_pts);
	
	if isempty(t_est_all_solutions) || size(t_est_all_solutions,2) < 1
		% No solution
	else
		min_rot_err = inf;
		for sol_idx = 1:size(t_est_all_solutions,2)
			if size(R_est_all_solutions,3) >= sol_idx
				R_sol = R_est_all_solutions(:,:,sol_idx);
				t_sol = t_est_all_solutions(:,sol_idx);
				
				R_err_mat = R_sol' * R_gt;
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
	R_error_matrix = R_est' * R_gt;
	rotation_error_rad = acos((trace(R_error_matrix) - 1) / 2);
	rotation_error_deg = rad2deg(rotation_error_rad);
end


fprintf('Rot Err: %.3f deg\n', rotation_error_deg);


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