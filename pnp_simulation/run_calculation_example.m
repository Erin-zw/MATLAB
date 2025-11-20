%% 视觉系统参数计算程序

% --- 1. 清理工作区 ---
clc;        % 清空命令行窗口
clear;      % 清除工作区变量
close all;  % 关闭所有图形窗口

% --- 2. 设置输入参数 ---
cam.x_res = 2448;       % 水平分辨率 (pixels)
cam.y_res = 2048;       % 垂直分辨率 (pixels)
cam.s_um  = 3.4;        % 像元尺寸 (μm)
lens.f_mm = 35;         % 镜头焦距 (mm)
f_pixel = lens.f_mm * 1000 / cam.s_um;

% 系统设置
sys.D_mm = 3000;         % 工作距离 (mm)
sys.p    = 0.05;        % 目标希望占满视场的比例

% --- 3. 调用计算函数 ---
% 将参数传入核心函数，并接收返回的结果结构体
results = calculateVisionSystemParams(cam.x_res, cam.y_res, cam.s_um, lens.f_mm, sys.D_mm, sys.p);

% --- 4. 显示结果 ---
fprintf('--------- 输入参数 ---------\n');
fprintf('相机分辨率 (H x V):    %d x %d 像素\n', cam.x_res, cam.y_res);
fprintf('像元尺寸:               %.2f μm\n', cam.s_um);
fprintf('镜头焦距:               %d mm\n', lens.f_mm);
fprintf('工作距离:               %d mm\n', sys.D_mm);
fprintf('目标视场占比:           %.0f %%\n', sys.p * 100);
fprintf('\n');

fprintf('--------- 计算结果 ---------\n');
fprintf('传感器物理尺寸 (H x V): %.3f mm x %.3f mm\n', results.sensor_width_mm, results.sensor_height_mm);
fprintf('像素焦距 f_pixel = %.2f\n ', f_pixel);
fprintf('---------------------------------\n');
fprintf('水平视场角 (FOV_x):     %.2f 度\n', results.fov_x_deg);
fprintf('垂直视场角 (FOV_y):     %.2f 度\n', results.fov_y_deg);
fprintf('\n');
fprintf('在 %dmm 工作距离下:\n', sys.D_mm);
fprintf('  - 水平视场大小 (H_x): %.2f mm\n', results.H_x_mm);
fprintf('  - 垂直视场大小 (H_y): %.2f mm\n', results.H_y_mm);
fprintf('\n');
fprintf('为了使目标至少占据 %.0f%% 的视场:\n', sys.p * 100);
fprintf('  - 目标水平尺寸应不小于: %.2f mm\n', results.target_size_x_mm);
fprintf('  - 目标垂直尺寸应不小于: %.2f mm\n', results.target_size_y_mm);
fprintf('---------------------------------\n');