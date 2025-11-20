close all;
clc;
clear;

% --- 1. 定义靶标设计参数 ---
d = 50;           % 点在行内的水平间距 (mm)
h = 30;           % 两个深度平面之间的高度差 (mm)
row_spacing = 50; % 行与行之间的垂直间距 (mm)

% --- 2. 计算16个标记点的3D坐标 ---
XXw = zeros(16, 3);
ids = 1:16;

% --- 第1行 (3个点), ID: 1-3 ---
y_pos = 2 * row_spacing;
z_pos = h / 2;
x_pos = linspace(-d, d, 3);
XXw(1:3, :) = [x_pos', repmat(y_pos, 3, 1), repmat(z_pos, 3, 1)];

% --- 第2行 (4个点), ID: 4-7 ---
y_pos = 1 * row_spacing;
z_pos = -h / 2;
x_pos = linspace(-1.5*d, 1.5*d, 4);
XXw(4:7, :) = [x_pos', repmat(y_pos, 4, 1), repmat(z_pos, 4, 1)];

% --- 第3行 (4个锚点), ID: 8-11 ---
y_pos = 0;
z_pos = h / 2;
XXw(8, :)  = [-d, y_pos, z_pos];
XXw(9, :)  = [ 0, y_pos, z_pos];
XXw(10, :) = [ d, y_pos, z_pos];
XXw(11, :) = [ 0, y_pos + d/2, z_pos]; % 【关键】偏置点，打破对称性
anchor_indices = 8:11;

% --- 第4行 (4个点), ID: 12-15 ---
y_pos = -1 * row_spacing;
z_pos = -h / 2;
x_pos = linspace(-1.5*d, 1.5*d, 4);
XXw(12:15, :) = [x_pos', repmat(y_pos, 4, 1), repmat(z_pos, 4, 1)];

% --- 第5行 (1个点), ID: 16 ---
y_pos = -2 * row_spacing;
z_pos = h / 2;
XXw(16, :) = [0, y_pos, z_pos];


% --- 3. 3D 可视化 ---
figure('Name', '方案A：交错层叠靶标3D模型', 'Color', 'w', 'Position', [100, 100, 800, 700]);
ax = axes;
hold(ax, 'on');

% 定义两个平面的颜色
color_plane1 = [0.85, 0.95, 1]; % 浅蓝色 (z = h/2)
color_plane2 = [1, 0.95, 0.85]; % 浅橙色 (z = -h/2)

% 绘制点所在的平面以增强立体感
plane1_z = h/2;
plane2_z = -h/2;
x_lim = [-2*d, 2*d];
y_lim = [-2.5*row_spacing, 2.5*row_spacing];

patch(ax, [x_lim(1) x_lim(2) x_lim(2) x_lim(1)], [y_lim(1) y_lim(1) y_lim(2) y_lim(2)], [plane1_z plane1_z plane1_z plane1_z], color_plane1, 'FaceAlpha', 0.3, 'EdgeColor', 'none');
patch(ax, [x_lim(1) x_lim(2) x_lim(2) x_lim(1)], [y_lim(1) y_lim(1) y_lim(2) y_lim(2)], [plane2_z plane2_z plane2_z plane2_z], color_plane2, 'FaceAlpha', 0.3, 'EdgeColor', 'none');

% 绘制所有标记点
scatter3(ax, XXw(:,1), XXw(:,2), XXw(:,3), 120, 'b', 'filled', 'DisplayName', '普通标记点');

% 高亮显示锚点
scatter3(ax, XXw(anchor_indices,1), XXw(anchor_indices,2), XXw(anchor_indices,3), ...
         200, 'r', 'filled', 'MarkerEdgeColor', 'k', 'LineWidth', 1.5, 'DisplayName', '锚点');

% 连接锚点以显示其星座形状
anchor_shape_idx = [8, 9, 10, 8, 11, 9]; % 连接路径
plot3(ax, XXw(anchor_shape_idx,1), XXw(anchor_shape_idx,2), XXw(anchor_shape_idx,3), ...
      'r-', 'LineWidth', 2, 'HandleVisibility', 'off');

% 为每个点添加ID标签
for i = 1:size(XXw, 1)
    text(ax, XXw(i,1)+5, XXw(i,2), XXw(i,3), num2str(i), 'FontSize', 10, 'Color', 'k');
end

% 设置图形属性
axis equal;
grid on;
view(30, 20); % 设置一个好的观察视角
xlabel('X 轴 (mm)');
ylabel('Y 轴 (mm)');
zlabel('Z 轴 (mm)');
title('方案A: 带有4点锚点的交错层叠靶标设计', 'FontSize', 14);
legend('show', 'Location', 'northeast');
rotate3d on; % 允许用鼠标旋转图形

hold(ax, 'off');

% 打印坐标到控制台，方便查阅
fprintf('生成了 %d 个点的3D坐标 (单位: mm):\n', size(XXw,1));
disp('ID,     X,      Y,      Z');
disp([ids', XXw]);

