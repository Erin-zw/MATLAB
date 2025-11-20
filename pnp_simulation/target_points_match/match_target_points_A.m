close all; clc; clear;
addpath target_points_match;
addpath SRPnP;
addpath others;

% --- 1. 准备工作 ---
% 加载方案C的3D靶标模型
XXw = define_target_A();
% 定义虚拟相机参数
camera_params = cameraParameters('IntrinsicMatrix', [1600 0 0; 0 1600 0; 960 540 1]);
image_size = [1080, 1920];
% --- 2. 模拟场景 ---
% 生成一个带角度旋转的随机位姿
max_angle_deg = 30;
rand_angles_rad = deg2rad((rand(1,3) - 0.5) * 2 * max_angle_deg);
R_gt = eul2rotm(rand_angles_rad, 'ZYX');
t_gt = [ (rand-0.5)*100; (rand-0.5)*100; 1200 + rand*600 ];
pose_gt = rigid3d(R_gt, t_gt');
% 投影并添加噪声
pts_2d_ideal = worldToImage(camera_params, pose_gt.Rotation, pose_gt.Translation, XXw);
noise_level = 0.5;
disp(size(XXw, 1));
detected_pts = pts_2d_ideal + randn(size(pts_2d_ideal)) * noise_level;


% --- 【新增】对检测到的点进行随机打乱处理 ---
fprintf('正在打乱检测点的顺序以验证算法鲁棒性...\n');
num_pts = size(detected_pts, 1);
random_indices = randperm(num_pts);
detected_pts_shuffled = detected_pts(random_indices, :);


% --- 3. 使用K-Means聚类进行区分 ---
fprintf('正在对检测点进行K-Means聚类 (K=3)...\n');
tic;
% K-Means核心代码:
% 'Replicates', 5 表示算法会运行5次，以避免陷入局部最优解
[cluster_idx, cluster_centers] = kmeans(detected_pts_shuffled, 3, 'Replicates', 5);
toc;

% --- 4. 识别簇并提取信息 ---
cluster_counts = accumarray(cluster_idx, 1);
kmeans_label_a = find(cluster_counts == 3);
kmeans_label_b = find(cluster_counts == 5);
kmeans_label_c = find(cluster_counts == 6);

% 对实际统计到的点数和期望的点数都进行升序排序
expected_counts = [3; 5; 6];
sorted_actual_counts = sort(cluster_counts);
sorted_expected_counts = sort(expected_counts);

% 使用 isequal 检查排序后的两个向量是否完全相同
if ~isequal(sorted_actual_counts, sorted_expected_counts)
    % 如果不相同，说明聚类结果不符合预期 (例如变成了 [4, 4, 6] 等)
    fprintf('聚类失败！实际的簇点数分布为: %s\n', mat2str(cluster_counts'));
    error('聚类失败：各部分的点数量 ( %s ) 与预期的 [3, 5, 6] 不匹配。', mat2str(cluster_counts'));
end


% 提取各簇的点和中心
points_in_a = detected_pts_shuffled(cluster_idx == kmeans_label_a, :);
points_in_b = detected_pts_shuffled(cluster_idx == kmeans_label_b, :);
points_in_c = detected_pts_shuffled(cluster_idx == kmeans_label_c, :);

if ~isequal(size(points_in_a, 1), 3) || ~isequal(size(points_in_b, 1), 5) || ~isequal(size(points_in_c, 1), 6)
    fprintf('聚类失败！');
    error('聚类失败：各部分的点数量 ( %s ) 与预期的 [3, 5, 6] 不匹配。', mat2str(cluster_counts'));
end
fprintf('聚类成功，各簇点数分布符合预期 [3, 5, 6]。\n');


ref_point_a_center = cluster_centers(kmeans_label_a, :);
ref_point_c_center = cluster_centers(kmeans_label_c, :);

% --- 5. 为 a 簇的点分配 ID (1, 2, 3) ---
distances_a_to_c = vecnorm(points_in_a - ref_point_c_center, 2, 2);
[~, sort_order_a] = sort(distances_a_to_c, 'descend');
assigned_ids_a = zeros(3, 1);
assigned_ids_a(sort_order_a(1)) = 1;
assigned_ids_a(sort_order_a(2)) = 2;
assigned_ids_a(sort_order_a(3)) = 3;

% --- 6. 为 c 簇的点分配 ID (9-14) ---
assigned_ids_c = zeros(6, 1);
distances_c_to_a = vecnorm(points_in_c - ref_point_a_center, 2, 2);
[~, min_dist_idx_c] = min(distances_c_to_a);
[~, max_dist_idx_c] = max(distances_c_to_a);
assigned_ids_c(min_dist_idx_c) = 9;
assigned_ids_c(max_dist_idx_c) = 14;
remaining_indices_c = find(assigned_ids_c == 0);
remaining_points_c = points_in_c(remaining_indices_c, :);
[~, sort_order_x_c] = sort(remaining_points_c(:, 1), 'ascend');
assigned_ids_c(remaining_indices_c(sort_order_x_c(1))) = 10;
assigned_ids_c(remaining_indices_c(sort_order_x_c(2))) = 11;
assigned_ids_c(remaining_indices_c(sort_order_x_c(3))) = 12;
assigned_ids_c(remaining_indices_c(sort_order_x_c(4))) = 13;

% --- 7. 【新增】为 b 簇的点分配 ID (4-8) ---
assigned_ids_b = zeros(5, 1); % 初始化ID数组

% --- 7.1. 识别 ID 4 和 8 ---
% 计算到a簇中心的距离，找到最近的点 (ID 4)
distances_b_to_a = vecnorm(points_in_b - ref_point_a_center, 2, 2);
[~, min_dist_idx_to_a] = min(distances_b_to_a);
assigned_ids_b(min_dist_idx_to_a) = 4;

% 计算到c簇中心的距离，找到最近的点 (ID 8)
distances_b_to_c = vecnorm(points_in_b - ref_point_c_center, 2, 2);
[~, min_dist_idx_to_c] = min(distances_b_to_c);
assigned_ids_b(min_dist_idx_to_c) = 8;

% --- 7.2. 识别 ID 5, 6, 7 ---
% 找到剩余的3个点的索引
remaining_indices_b = find(assigned_ids_b == 0);
% 提取这3个点的坐标
remaining_points_b = points_in_b(remaining_indices_b, :);

% 根据X坐标降序排序
[~, sort_order_x_b] = sort(remaining_points_b(:, 1), 'ascend');

% 根据排序结果分配ID
assigned_ids_b(remaining_indices_b(sort_order_x_b(1))) = 5;
assigned_ids_b(remaining_indices_b(sort_order_x_b(2))) = 6;
assigned_ids_b(remaining_indices_b(sort_order_x_b(3))) = 7;

% --- 8. 可视化所有结果 ---
figure('Name', 'Final ID Assignment for All Clusters', 'Color', 'w');
hold on;

% 使用 gscatter 绘制所有点
h = gscatter(detected_pts_shuffled(:,1), detected_pts_shuffled(:,2), cluster_idx, 'rgb', 'osd', 10);
title('对所有簇进行 ID 分配', 'FontSize', 16);
xlabel('X Coordinate', 'FontSize', 12);
ylabel('Y Coordinate', 'FontSize', 12);

% 突出显示簇的中心点
plot(cluster_centers(:,1), cluster_centers(:,2), 'kx', 'MarkerSize', 15, 'LineWidth', 3);

% 为 a 簇的点标注 ID
for i = 1:size(points_in_a, 1)
    text(points_in_a(i,1) + 0.5, points_in_a(i,2), sprintf('ID: %d', assigned_ids_a(i)), ...
         'FontSize', 12, 'FontWeight', 'bold', 'Color', 'black');
end
% 为 b 簇的点标注 ID
for i = 1:size(points_in_b, 1)
    text(points_in_b(i,1) + 0.5, points_in_b(i,2), sprintf('ID: %d', assigned_ids_b(i)), ...
         'FontSize', 12, 'FontWeight', 'bold', 'Color', 'black');
end
% 为 c 簇的点标注 ID
for i = 1:size(points_in_c, 1)
    text(points_in_c(i,1) + 0.5, points_in_c(i,2), sprintf('ID: %d', assigned_ids_c(i)), ...
         'FontSize', 12, 'FontWeight', 'bold', 'Color', 'black');
end

% 添加图例
legend([h; findobj(gca, 'Type', 'Line', 'Marker', 'x')], ...
       'Cluster A (3 pts)', 'Cluster B (5 pts)', 'Cluster C (6 pts)', 'Cluster Centers', ...
       'Location', 'best');
       
grid on;
axis equal;
hold off;

% --- 9. 最终输出 ---
% 将所有ID和坐标整合到一个结构体中，方便后续使用
final_result = struct();
final_result.a = sortrows([points_in_a, assigned_ids_a], 3); % 按ID排序
final_result.b = sortrows([points_in_b, assigned_ids_b], 3); % 按ID排序
final_result.c = sortrows([points_in_c, assigned_ids_c], 3); % 按ID排序

disp('--- 最终识别结果 (按ID排序) ---');
disp('a 簇 (ID 1-3):');
disp('   X-Coord    Y-Coord      ID');
disp(final_result.a);

disp('b 簇 (ID 4-8):');
disp('   X-Coord    Y-Coord      ID');
disp(final_result.b);

disp('c 簇 (ID 9-14):');
disp('   X-Coord    Y-Coord      ID');
disp(final_result.c);


% --- 10. 【最终整合】将所有点按ID顺序放入一个14x2数组中 ---

% 从已经按ID排序的 final_result 结构体中提取坐标
coords_a_sorted = final_result.a(:, 1:2); % ID 1-3
coords_b_sorted = final_result.b(:, 1:2); % ID 4-8
coords_c_sorted = final_result.c(:, 1:2); % ID 9-14

% 按照 a -> b -> c 的顺序垂直拼接所有坐标
% 形成最终的、按ID 1-14 排序的 14x2 数组
ordered_points = [coords_a_sorted; coords_b_sorted; coords_c_sorted];

% 在命令窗口显示最终的有序数组
fprintf('\n\n--- 最终整合的有序点集 (14x2) ---\n');
disp('按ID 1-14 排序:');
disp(ordered_points);


% --- 11. pnp算法求解相机位姿 ---
K = camera_params.IntrinsicMatrix'; % 注意：IntrinsicMatrix存储的是转置后的K

% 提取内参: fx, fy, cx, cy
fx = K(1,1);
fy = K(2,2);
cx = K(1,3);
cy = K(2,3);

% detected_pts 是一个 N x 2 的矩阵，[u, v]
u = ordered_points(:, 1);
v = ordered_points(:, 2);

% 应用公式计算归一化坐标
x_n = (u - cx) / fx;
y_n = (v - cy) / fy;

% 将结果合并成一个 N x 2 的矩阵
normalized_pts_math = [x_n, y_n];

[R2, t2] = SRPnP1(XXw', normalized_pts_math');
err = cal_pose_err([R_gt', t_gt], [R2, t2]);
disp('pnp算法计算得到的位姿误差为：');
disp(err);
