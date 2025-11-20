close all;
clear;
clc;

% 读取文件中的坐标
data = load('C:\\Users\\duoleimu\\source\\repos\\Steger_matlab\\Steger_matlab\\subpixels.txt');

% 提取x和y坐标
x = data(:, 1);
y = data(:, 2);

% 创建散点图
figure; % 创建新的图形窗口
scatter(y, -x, '.', 'MarkerFaceColor', 'b'); % 绘制蓝色填充的散点
xlabel('X Coordinate'); % x轴标签
ylabel('Y Coordinate'); % y轴标签
title('Scatter Plot of Subpixel Coordinates'); % 图表标题
axis equal; % 设置x和y轴的比例相等
grid on; % 开启网格