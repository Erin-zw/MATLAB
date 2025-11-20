function [ordered_points, success, message] = match_points(detected_pts, do_visualization)
% MATCH_POINTS - 对检测到的14个点进行聚类和ID识别
%
%   该函数实现了对一个包含3、5、6个点的三组目标点的匹配逻辑。
%   它首先使用k-means进行聚类，然后根据几何约束识别每个点的ID，
%   最终输出一个按ID 1-14 排序的点坐标矩阵。
%
% Inputs:
%   detected_pts:      N x 2 矩阵，包含检测到的N个点的(x, y)像素坐标。
%                      函数内部会打乱顺序以保证鲁棒性。
%   do_visualization:  (可选) 布尔值。如果为true，则绘制匹配过程的可视化图形。
%                      默认为 false。
%
% Outputs:
%   ordered_points:    14 x 2 矩阵。如果匹配成功，包含按ID 1-14 排序后的点坐标。
%                      如果匹配失败，此变量为空矩阵 []。
%   success:           布尔值。如果匹配成功，为true；否则为false。
%   message:           字符串。描述匹配成功或失败的原因。
%
% Author: Chen Wu
% Date: 2025-06-20

% --- 0. 参数和默认值处理 ---
if nargin < 2
    do_visualization = false;
end

% 初始化输出
ordered_points = [];
success = false;
message = '';

% --- 1. 对输入点进行随机打乱，以确保算法的鲁棒性 ---
num_pts = size(detected_pts, 1);
if num_pts ~= 14
    message = sprintf('输入点数 (%d) 不等于14，无法进行匹配。', num_pts);
    return; % 直接退出函数
end
random_indices = randperm(num_pts);
detected_pts_shuffled = detected_pts(random_indices, :);

% --- 2. 使用K-Means聚类 ---
try
    [cluster_idx, cluster_centers] = kmeans(detected_pts_shuffled, 3, 'Replicates', 5, 'Options', statset('Display','off'));
catch ME
    message = ['K-Means聚类执行失败: ', ME.message];
    return;
end

% --- 3. 验证聚类结果 ---
cluster_counts = accumarray(cluster_idx, 1);
expected_counts = [3; 5; 6];
if ~isequal(sort(cluster_counts), sort(expected_counts))
    message = sprintf('聚类失败：各簇的点数量 (%s) 与预期的 [3, 5, 6] 不匹配。', mat2str(cluster_counts'));
    return;
end

% --- 4. 提取各簇的点和中心 ---
kmeans_label_a = find(cluster_counts == 3);
kmeans_label_b = find(cluster_counts == 5);
kmeans_label_c = find(cluster_counts == 6);

points_in_a = detected_pts_shuffled(cluster_idx == kmeans_label_a, :);
points_in_b = detected_pts_shuffled(cluster_idx == kmeans_label_b, :);
points_in_c = detected_pts_shuffled(cluster_idx == kmeans_label_c, :);

ref_point_a_center = cluster_centers(kmeans_label_a, :);
ref_point_c_center = cluster_centers(kmeans_label_c, :);

% --- 5. 对每个簇进行ID分配 ---
% a 簇 (ID 1-3)
distances_a_to_c = vecnorm(points_in_a - ref_point_c_center, 2, 2);
[~, sort_order_a] = sort(distances_a_to_c, 'descend');
assigned_ids_a = zeros(3, 1);
assigned_ids_a(sort_order_a) = [1; 2; 3]; % 更简洁的写法

% c 簇 (ID 9-14)
assigned_ids_c = zeros(6, 1);
distances_c_to_a = vecnorm(points_in_c - ref_point_a_center, 2, 2);
[~, min_dist_idx_c] = min(distances_c_to_a);
[~, max_dist_idx_c] = max(distances_c_to_a);
assigned_ids_c(min_dist_idx_c) = 9;
assigned_ids_c(max_dist_idx_c) = 14;
remaining_indices_c = find(assigned_ids_c == 0);
[~, sort_order_x_c] = sort(points_in_c(remaining_indices_c, 1), 'ascend');
assigned_ids_c(remaining_indices_c(sort_order_x_c)) = [10; 11; 12; 13];

% b 簇 (ID 4-8)
assigned_ids_b = zeros(5, 1);
distances_b_to_a = vecnorm(points_in_b - ref_point_a_center, 2, 2);
[~, min_dist_idx_to_a] = min(distances_b_to_a);
assigned_ids_b(min_dist_idx_to_a) = 4;
distances_b_to_c = vecnorm(points_in_b - ref_point_c_center, 2, 2);
[~, min_dist_idx_to_c] = min(distances_b_to_c);
assigned_ids_b(min_dist_idx_to_c) = 8;
remaining_indices_b = find(assigned_ids_b == 0);
[~, sort_order_x_b] = sort(points_in_b(remaining_indices_b, 1), 'ascend');
assigned_ids_b(remaining_indices_b(sort_order_x_b)) = [5; 6; 7];

% --- 6. 整合并排序最终结果 ---
final_result.a = sortrows([points_in_a, assigned_ids_a], 3);
final_result.b = sortrows([points_in_b, assigned_ids_b], 3);
final_result.c = sortrows([points_in_c, assigned_ids_c], 3);

coords_a_sorted = final_result.a(:, 1:2);
coords_b_sorted = final_result.b(:, 1:2);
coords_c_sorted = final_result.c(:, 1:2);

ordered_points = [coords_a_sorted; coords_b_sorted; coords_c_sorted];
success = true;
message = '所有点匹配成功。';

% --- 7. (可选) 可视化 ---
if do_visualization
    figure('Name', 'Target Points Matching Result', 'Color', 'w');
    hold on;
    h = gscatter(detected_pts_shuffled(:,1), detected_pts_shuffled(:,2), cluster_idx, 'rgb', 'osd', 10);
    plot(cluster_centers(:,1), cluster_centers(:,2), 'kx', 'MarkerSize', 15, 'LineWidth', 3);
    
    labels_a = num2str(final_result.a(:, 3));
    labels_b = num2str(final_result.b(:, 3));
    labels_c = num2str(final_result.c(:, 3));

    text(final_result.a(:,1) + 5, final_result.a(:,2), labels_a, 'FontSize', 10, 'FontWeight', 'bold');
    text(final_result.b(:,1) + 5, final_result.b(:,2), labels_b, 'FontSize', 10, 'FontWeight', 'bold');
    text(final_result.c(:,1) + 5, final_result.c(:,2), labels_c, 'FontSize', 10, 'FontWeight', 'bold');

    title('点匹配结果', 'FontSize', 16);
    xlabel('X Coordinate (pixels)', 'FontSize', 12);
    ylabel('Y Coordinate (pixels)', 'FontSize', 12);
    legend([h; findobj(gca, 'Type', 'Line', 'Marker', 'x')], 'Cluster A (3 pts)', 'Cluster B (5 pts)', 'Cluster C (6 pts)', 'Cluster Centers', 'Location', 'best');
    grid on; axis equal; hold off;
end

end