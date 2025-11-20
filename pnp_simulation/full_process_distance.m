% ************工作距离的影响 (仅点特征方法)*************
close all;
clc;
clear;

% --- 添加必要的路径 ---
addpath epnp;
addpath others; % 假设 angle2dcm, cal_pose_err 等函数在这里

% --- 实验参数设置 ---
rng(2) % 随机数种子

% --- 主要修改 1: 改变实验变量 ---
% 原来的变量是噪声或点数，现在改为工作距离 dis0_list (单位: mm)
dis0_list = 1000:200:3000; % 工作距离范围 [1m, 1.2m, ..., 2m]
fixed_nl = 0.1;            % 将噪声水平固定为 0.1 像素
fixed_npt_calib = 20;      % 将特征点数量固定
num = 1000;                 % 每个距离下的重复实验次数

% --- 数据结构初始化 (现在基于 dis0_list 的长度) ---
A = zeros(size(dis0_list));
B = zeros(num,1);
C = zeros(1,length(dis0_list));
D = zeros(1,num);

% 只保留一种方法：基于点特征的 PnP
method_list = struct(...
    'name', {'PnP'}, ...
    'mean_r', A, 'mean_t', A, ...
    'med_r', A, 'med_t', A, ...
    'std_r', A, 'std_t', A, ...
    'r', B, 't', B, ...
    'mean_AX', A, 'mean_AY', A, 'mean_AZ', A, ...
    'mean_X', A, 'mean_Y', A, 'mean_Z', A, ...
    'RMS_AX', C, 'RMS_AY', C, 'RMS_AZ', C, ...
    'RMS_X', C, 'RMS_Y', C, 'RMS_Z', C, ...
    'delta_AX', D, 'delta_AY', D, 'delta_AZ', D, ...
    'delta_X', D, 'delta_Y', D, 'delta_Z', D, ...
    'marker', {'o'}, 'color', {'b'}, 'markerfacecolor', {'n'}, 'linestyle', {'-'} ...
);

% --- 实验主循环 (现在遍历 dis0_list) ---
for i = 1:length(dis0_list)
    
    % --- 主要修改 2: 设置当前循环的变量 ---
    dis0 = dis0_list(i);          % 当前使用的工作距离
    nl = fixed_nl;                % 噪声水平在所有实验中保持不变
    npt_calib = fixed_npt_calib;  % 特征点数量在所有实验中保持不变
    fprintf('dis0 = %d mm: ', dis0);
    
    for j = 1:num
        
        % 控制随机数种子，确保每次比较都在相同的随机场景下进行
        rng(j); 
        
        %% =================================================================
        %  第一部分: 参考系统位姿标定 (模拟)
        % =================================================================
        
        % 这部分的参数保持不变
        width_ref = 2560; height_ref = 2560;
        dis1_ref = 100; kr_ref = 0.05;
        F_ref = dis1_ref / kr_ref;
        K_ref = [F_ref, 0, width_ref/2; 0, F_ref, height_ref/2; 0, 0, 1];

        R_e2p = angle2dcm(0, 0, 0, 'XYZ');
        t_e2p = [0; 0; 0];
        G_e2p_t0 = [[R_e2p, t_e2p]; [0 0 0 1]];

        R_ref2p = angle2dcm(0, 0, 0, 'XYZ');
        t_ref2p = [0; 0; -dis1_ref];
        G_ref2p_t0 = [[R_ref2p, t_ref2p]; [0 0 0 1]];
        
        R_mea2ele = angle2dcm(90*pi/180, 0, 90*pi/180, 'XYZ');
        t_mea2ele = [0; 0; 50];
        G_mea2ele_t0 = [[R_mea2ele, t_mea2ele]; [0 0 0 1]];

        pitch_Angle = 0; yaw_Angle = 30; roll_Angle = 30;
        Ax1 = pitch_Angle * 2 * (rand() - 0.5);
        Ay1 = yaw_Angle * 2 * (rand() - 0.5);
        Az1 = roll_Angle * 2 * (rand() - 0.5);
        delta_R = angle2dcm(Ax1*pi/180, Ay1*pi/180, Az1*pi/180, 'XYZ');
        delta_R = angle2dcm(0, 0, Az1*pi/180, 'XYZ');
        
        X_dis = 1; Y_dis = 1; Z_dis = 1; 
        x1 = X_dis * 2 * (rand() - 0.5);
        y1 = Y_dis * 2 * (rand() - 0.5);
        z1 = Z_dis * 2 * (rand() - 0.5);
        delta_tc = [x1; y1; z1];       
        delta_t = -delta_R * delta_tc;
        G_delta_ele = [delta_R, delta_t; 0, 0, 0, 1];
        
        G_delta_plane = G_e2p_t0 * G_delta_ele / G_e2p_t0;
        G_ref2p_t1 = G_delta_plane * G_ref2p_t0;
        
        squareSize = 2; numRows = 22; numCols = 21; npt = numRows*numCols;
        XXw_target = [];
        for flag_row = 1:numRows
            for flag_col = 1:numCols
                x = (flag_row - 1) * squareSize - (numRows - 1) * squareSize / 2;
                y = (flag_col - 1) * squareSize - (numCols - 1) * squareSize / 2;
                z = 0;
                XXw_target = [XXw_target; x, y, z];
            end
        end
        
        XXc_t1 = G_ref2p_t1 \ [XXw_target'; ones(1, npt)];
        xx_t1 = [XXc_t1(1,:)./XXc_t1(3,:); XXc_t1(2,:)./XXc_t1(3,:)] * F_ref;
        xx_t1(1,:) = xx_t1(1,:) + K_ref(1,3);
        xx_t1(2,:) = xx_t1(2,:) + K_ref(2,3);
        xxn_t1 = xx_t1 + randn(2, npt) * nl;
        xxn_norm_t1 = [xxn_t1(1,:) - K_ref(1,3); xxn_t1(2,:) - K_ref(2,3)] / F_ref;
        
        [Rref_t1, tref_t1] = SRPnP1(XXw_target', xxn_norm_t1);
        
        G_p2ref_t1 = [Rref_t1, tref_t1; 0, 0, 0, 1];
        G_ele2ref_t1 = G_p2ref_t1 * G_e2p_t0;
        
        %% =================================================================
        %  第二部分: 测量系统位姿标定 (基于点特征)
        % =================================================================
        
        % --- 主要修改 3: 使用循环变量 dis0 ---
        % (注意：原先的硬编码 dis0 = 3000; 已被移除)
        width = 5120; height = 5120;
        F = 20000;
        kr = dis0 / F;
        K = [F, 0, width/2; 0, F, height/2; 0, 0, 1];
        
        R_gt = rodrigues(randn(3,1));  
        Xc = zeros(3, npt_calib);
        for p = 1:npt_calib
            Xc(1, p) = 2 * (rand() - 0.5) * 125;
            Xc(2, p) = 2 * (rand() - 0.5) * 125;
            % 3D点的深度现在也由 dis0 控制
            Xc(3, p) = xrand(1, 1, [dis0 - 125, dis0 + 125]);
        end
        t_gt = mean(Xc, 2);
        XXw_calib = R_gt \ (Xc - repmat(t_gt, 1, npt_calib)); 
        G_scan2mea_t1_real = [R_gt, t_gt; 0, 0, 0, 1];

        xx = [Xc(1,:)./Xc(3,:); Xc(2,:)./Xc(3,:)] * F;
        xx(1,:) = xx(1,:) + K(1,3);
        xx(2,:) = xx(2,:) + K(2,3);
        xxn = xx + randn(2, npt_calib) * nl;
        xxn_norm = [xxn(1,:) - K(1,3); xxn(2,:) - K(2,3)] / F;
        
        [R1, t1] = SRPnP1(XXw_calib, xxn_norm);
        G_scan2mea_t1_est = [R1, t1; 0, 0, 0, 1];

        %% =================================================================
        %  第三部分: 系统总误差计算
        % =================================================================
        
        G_sacn2ref_t1_test = G_ele2ref_t1 * G_mea2ele_t0 * G_scan2mea_t1_est;
        G_sacn2ref_t1_real = G_ref2p_t0 \ G_e2p_t0 / G_delta_ele * G_mea2ele_t0 * G_scan2mea_t1_real;
        
        tempy = cal_pose_err(G_sacn2ref_t1_test(1:3, :), G_sacn2ref_t1_real(1:3, :));
        
        method_list(1).r(j) = tempy(1);
        method_list(1).t(j) = tempy(2) * 1000; % 绝对误差um
        
        degree = 180 / pi;
        [Ax_R1, Ay_R1, Az_R1] = dcm2angle(G_sacn2ref_t1_test(1:3, 1:3), "XYZ");
        [Ax1, Ay1, Az1] = dcm2angle(G_sacn2ref_t1_real(1:3, 1:3), "XYZ");
        y1 = abs([Ax1; Ay1; Az1] - [Ax_R1; Ay_R1; Az_R1]);
        y2 = abs(G_sacn2ref_t1_real(1:3, 4) - G_sacn2ref_t1_test(1:3, 4));
      
        method_list(1).delta_AX(j) = y1(1) * degree;
        method_list(1).delta_AY(j) = y1(2) * degree;
        method_list(1).delta_AZ(j) = y1(3) * degree;
        
        method_list(1).delta_X(j) = y2(1) * 1000;
        method_list(1).delta_Y(j) = y2(2) * 1000;
        method_list(1).delta_Z(j) = y2(3) * 1000;
        
        showpercent(j, num);
    end
    fprintf('\n');
    
    % --- 保存当前工作距离下的统计结果 ---
    method_list(1).mean_r(i) = mean(method_list(1).r);
    method_list(1).mean_t(i) = mean(method_list(1).t);
    % ... (其他统计量计算不变) ...
    method_list(1).med_r(i) = median(method_list(1).r);
    method_list(1).med_t(i) = median(method_list(1).t);
    method_list(1).std_r(i) = std(method_list(1).r);
    method_list(1).std_t(i) = std(method_list(1).t);

    method_list(1).RMS_AX(i) = rms(method_list(1).delta_AX);
    method_list(1).RMS_AY(i) = rms(method_list(1).delta_AY);
    method_list(1).RMS_AZ(i) = rms(method_list(1).delta_AZ);
    
    method_list(1).RMS_X(i) = rms(method_list(1).delta_X);
    method_list(1).RMS_Y(i) = rms(method_list(1).delta_Y);
    method_list(1).RMS_Z(i) = rms(method_list(1).delta_Z);
    
    method_list(1).mean_AX(i) = abs(mean(method_list(1).delta_AX));
    method_list(1).mean_AY(i) = abs(mean(method_list(1).delta_AY));
    method_list(1).mean_AZ(i) = abs(mean(method_list(1).delta_AZ));
    
    method_list(1).mean_X(i) = abs(mean(method_list(1).delta_X));
    method_list(1).mean_Y(i) = abs(mean(method_list(1).delta_Y));
    method_list(1).mean_Z(i) = abs(mean(method_list(1).delta_Z));
end

%% =================================================================
%  第四部分: 结果可视化
% =================================================================
close all;

% --- 主要修改 4: 更新绘图的 X 轴数据和标签 ---
new_x_axis_label = 'Working Distance (mm)';

% ---【新代码】定义保存路径和文件名 ---
save_path = './target_data/distance/';
% 确保文件夹存在
if ~exist(save_path, 'dir')
   mkdir(save_path);
   fprintf('Created directory: %s\n', save_path);
end
% dis0 在循环中定义，其最终值可用于命名。
% 使用 sprintf 构建包含 dis0 值的基本文件名。
file_base_name1 = sprintf('RMS_Errors_npts_%d', fixed_npt_calib);
file_base_name2 = sprintf('Overall_Errors_npts_%d', fixed_npt_calib);

% --- 绘制分解后的 RMS 误差图 ---
w = 1200; h = 600;
fig1 = figure('position', [100, 100, w, h]);
subplot(2, 3, 1)
xdrawgraph(dis0_list, [0, 1], method_list, 'RMS_AX', 'Pitch RMS Error', new_x_axis_label, 'Pitch RMS Error (degrees)');
grid on; axis auto;
subplot(2, 3, 2)
xdrawgraph(dis0_list, [0, 1], method_list, 'RMS_AY', 'Yaw RMS Error', new_x_axis_label, 'Yaw RMS Error (degrees)');
grid on; axis auto;
subplot(2, 3, 3)
xdrawgraph(dis0_list, [0, 1], method_list, 'RMS_AZ', 'Roll RMS Error', new_x_axis_label, 'Roll RMS Error (degrees)');
grid on; axis auto;
subplot(2, 3, 4)
xdrawgraph(dis0_list, [0, 1], method_list, 'RMS_X', '\DeltaX RMS Error', new_x_axis_label, 'X RMS Error (um)');
grid on; axis auto;
subplot(2, 3, 5)
xdrawgraph(dis0_list, [0, 1], method_list, 'RMS_Y', '\DeltaY RMS Error', new_x_axis_label, 'Y RMS Error (um)');
grid on; axis auto;
subplot(2, 3, 6)
xdrawgraph(dis0_list, [0, 1], method_list, 'RMS_Z', '\DeltaZ RMS Error', new_x_axis_label, 'Z RMS Error (um)');
grid on; axis auto;

% ---【新代码】保存第一幅图 ---
fig1_path_fig = fullfile(save_path, [file_base_name1, '.fig']);
savefig(fig1, fig1_path_fig);
fprintf('Saved figure to: %s\n', fig1_path_fig);

% --- 绘制总的旋转和平移误差图 ---
w = 800; h = 600;
fig2 = figure('position', [200, 200, w, h]);
subplot(2, 2, 1)
xdrawgraph(dis0_list, [0, 1], method_list, 'mean_r', 'Mean Rotation Error', new_x_axis_label, 'Rotation Error (degrees)');
grid on; axis auto;
subplot(2, 2, 2)
xdrawgraph(dis0_list, [0, 1], method_list, 'med_r', 'Median Rotation Error', new_x_axis_label, 'Rotation Error (degrees)');
grid on; axis auto;
subplot(2, 2, 3)
xdrawgraph(dis0_list, [0, 1], method_list, 'mean_t', 'Mean Translation Error', new_x_axis_label, 'Translation Error (um)');
grid on; axis auto;
subplot(2, 2, 4)
xdrawgraph(dis0_list, [0, 1], method_list, 'med_t', 'Median Translation Error', new_x_axis_label, 'Translation Error (um)');
grid on; axis auto;

% ---【新代码】保存第二幅图 ---
fig2_path_fig = fullfile(save_path, [file_base_name2, '.fig']);
savefig(fig2, fig2_path_fig);
fprintf('Saved figure to: %s\n', fig2_path_fig);

%% =================================================================
%  辅助函数定义
% =================================================================
function R = angle2dcm(angle1, angle2, angle3, sequence)
    angles = [angle1, angle2, angle3];
    R = eul2rotm(angles, upper(sequence));
end

function [angle1, angle2, angle3] = dcm2angle(R, sequence)
    angles = rotm2eul(R, upper(sequence));
    angle1 = angles(1);
    angle2 = angles(2);
    angle3 = angles(3);
end