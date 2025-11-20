% ************图像噪声的影响 (仅点特征方法)*************
close all;
clc;
clear;

% --- 添加必要的路径 ---
addpath epnp;
addpath SRPnP;
addpath others; % 假设 angle2dcm, cal_pose_err 等函数在这里

% --- 实验参数设置 ---
rng(2) % 随机数种子
nls = 0:0.01:0.1; % 噪声水平范围
% nls = 0:0.05:0.1; % 噪声水平范围
num = 1000; % 每个噪声水平下的重复实验次数

% --- 数据结构初始化 ---
A = zeros(size(nls));
B = zeros(num,1);
C = zeros(1,length(nls));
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

% --- 实验主循环 ---
for i = 1:length(nls)
    
    nl = nls(i);
    fprintf('nl = %.2f: ', nl);
    
    for j = 1:num
        %% =================================================================
        %  第一部分: 参考系统位姿标定 (模拟)
        % =================================================================
        
        % --- 定义物理系统和相机参数 ---
        % 相机分辨率，单位是像素，用于设置图像的主点(width/2, height/2)
        width_ref = 2448; 
        height_ref = 2048;
        % 参考距离，即工作距离，单位是mm，代表参考相机到平面靶标的距离
        dis1_ref = 100;
        % 放大倍率/空间分辨率，单位是mm/pixel
        % 描述了在参考距离处，图像上一个像素对应现实的多少尺寸
        % 这个参数反过来也定义了相机的视场FOV
        % 在30mm的工作距离处，整个视场的宽度是width_ref * kr_ref (mm)
        % kr_ref = 0.06;
        % 相机的等效焦距，单位是像素，也可以用像元尺寸计算
        % Focal_Length (mm) / Distance_to_Object (mm) = Size_on_Sensor (mm) / Size_of_Object (mm)
        F_ref = 1764;
        kr_ref = dis1_ref / F_ref;
        % 相机的内参矩阵
        K_ref = [F_ref, 0, width_ref/2; 0, F_ref, height_ref/2; 0, 0, 1];

        % --- 定义各组件之间的真实安装关系 (Ground Truth) ---
        % 从电机平台坐标系到平面靶标坐标系
        R_e2p = angle2dcm(0, 0, 0, 'XYZ');
        t_e2p = [0; 0; 0];
        G_e2p_t0 = [[R_e2p, t_e2p]; [0 0 0 1]];

        % 从参考相机坐标系到平面靶标坐标系
        R_ref2p = angle2dcm(0, 0, 0, 'XYZ');
        t_ref2p = [0; 0; -dis1_ref];
        G_ref2p_t0 = [[R_ref2p, t_ref2p]; [0 0 0 1]];
        
        % 从测量相机坐标系到电机平台坐标系
        % 先绕 X 轴旋转 90°，再绕 Z 轴旋转 90°
        R_mea2ele = angle2dcm(90*pi/180, 0, 90*pi/180, 'XYZ');
        t_mea2ele = [0; 0; 50];
        G_mea2ele_t0 = [[R_mea2ele, t_mea2ele]; [0 0 0 1]];

        % --- 模拟电机平台运动 ---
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
        
        % --- 计算运动后的位姿真值 ---
        G_delta_plane = G_e2p_t0 * G_delta_ele / G_e2p_t0;
        G_ref2p_t1 = G_delta_plane * G_ref2p_t0;
        
        % --- 生成靶标3D点和带噪声的2D观测 ---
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
        
        % --- 使用PnP求解参考相机位姿 ---
        [R2, t2] = SRPnP1(XXw_target', xxn_norm_t1);
        [Rref_t1, tref_t1] = SRPnP1(XXw_target', xxn_norm_t1);
        % [Rref_t1, tref_t1] = select_optimal(XXw_target', xxn_t1, R2, t2, K_ref);
        % [Rref_t1, tref_t1] = bundleAdjustment(XXw_target, xxn_t1', K_ref, R2, t2);
        
        G_p2ref_t1 = [Rref_t1, tref_t1; 0, 0, 0, 1];
        G_ele2ref_t1 = G_p2ref_t1 * G_e2p_t0;
        
        %% =================================================================
        %  第二部分: 测量系统位姿标定 (基于点特征)
        % =================================================================
        
        % --- 测量相机内参 ---
        width = 2448; height = 2048;
        dis0 = 3000; 
        F = 10294;
        % kr = dis0 / F;
        K = [F, 0, width/2; 0, F, height/2; 0, 0, 1];
        
        % --- 探针安装关系 ---
        % R_pt2scan = angle2dcm(90*pi/180, 0, 0, 'XYZ');
        % t_pt2scan = [0; 0; 10];
        % G_pt2scan = [[R_pt2scan, t_pt2scan]; [0 0 0 1]];
        
        % --- 探头到测量相机的位姿真值 (这是要求解的目标) ---
        R_gt = rodrigues(randn(3,1));  
        % 特征点数量
        npt_calib = 14;
        Xc = zeros(3, npt_calib);
        for p = 1:npt_calib
            % X,Y坐标的取值范围为[-125, 125]
            Xc(1, p) = 2 * (rand() - 0.5) * 125;
            Xc(2, p) = 2 * (rand() - 0.5) * 125;
            % Z坐标的深度范围[dis0 - 125, dis0 + 125]
            Xc(3, p) = xrand(1, 1, [dis0 - 125, dis0 + 125]);
        end
        % 计算这些3D点的质心，作为其平移真值
        % 因此立体靶标坐标系的原点被设置在质心位置处
        t_gt = mean(Xc, 2);
        % 根据相机坐标系下的点Xc， 反向求解这些点在立体靶标坐标系下的坐标
        XXw_calib = R_gt \ (Xc - repmat(t_gt, 1, npt_calib)); 
        G_scan2mea_t1_real = [R_gt, t_gt; 0, 0, 0, 1];

        % --- 生成点特征的2D观测 ---
        xx = [Xc(1,:)./Xc(3,:); Xc(2,:)./Xc(3,:)] * F;
        xx(1,:) = xx(1,:) + K(1,3);
        xx(2,:) = xx(2,:) + K(2,3);
        xxn = xx + randn(2, npt_calib) * nl;
        xxn_norm = [xxn(1,:) - K(1,3); xxn(2,:) - K(2,3)] / F;
        
        % --- 使用SRPnP求解位姿 ---
        [R1, t1] = SRPnP1(XXw_calib, xxn_norm);
        
        % --- 从多解中选择最优解 ---
        % t1_3 = [];
        % for t1_size = 1:size(t0, 2)
        %     t1_3(:, :, t1_size) = t0(:, t1_size);
        % end
        % [R1, t1] = select_optimal(XXw_calib, xxn, R0, t1_3, K);
        % [R1, t1] = bundleAdjustment(XXw_calib', xxn', K, R0, t0);

        G_scan2mea_t1_est = [R1, t1; 0, 0, 0, 1];

        %% =================================================================
        %  第三部分: 系统总误差计算
        % =================================================================
        
        % --- 计算最终估计位姿和真实位姿 ---
        G_sacn2ref_t1_test = G_ele2ref_t1 * G_mea2ele_t0 * G_scan2mea_t1_est;
        G_sacn2ref_t1_real = G_ref2p_t0 \ G_e2p_t0 / G_delta_ele * G_mea2ele_t0 * G_scan2mea_t1_real;
        
        % --- 计算位姿误差 ---
        tempy = cal_pose_err(G_sacn2ref_t1_test(1:3, :), G_sacn2ref_t1_real(1:3, :));
        
        % --- 存储误差结果 ---
        method_list(1).r(j) = tempy(1);
        method_list(1).t(j) = tempy(2) * 1000; % 绝对误差um
        
        % --- 计算并存储分解后的误差 ---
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
    
    % --- 保存当前噪声水平下的统计结果 ---
    method_list(1).mean_r(i) = mean(method_list(1).r);
    method_list(1).mean_t(i) = mean(method_list(1).t);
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
%  第四部分: 结果可视化并保存
% =================================================================
close all;

% --- 1. 定义保存路径和动态文件名 ---
% 创建目标文件夹，如果它不存在的话
output_folder = fullfile('.', 'target_data', 'noise_level');
if ~exist(output_folder, 'dir')
   mkdir(output_folder);
   fprintf('已创建文件夹: %s\n', output_folder);
end

% 构建包含 dis0 值的文件名基础部分。
% 我们假设在第二部分标定中使用的 dis0 是固定的，因此取其值。
% 注意：如果您的实验是遍历不同的dis0，这里的逻辑需要调整。
% 在当前代码中，dis0=1000是固定的。
dis0_for_naming = dis0; % 从第二部分的参数中获取
filename_base = sprintf('dis0_%dmm_nl_%.2fto%.2f', ...
                        dis0_for_naming, nls(1), nls(end));

% --- 2. 绘制分解后的 RMS 误差图并保存 ---
w = 1200; h = 600;
fig1 = figure('position', [100, 100, w, h]); % 为 figure 指定一个句柄 fig1

subplot(2, 3, 1)
xdrawgraph(nls, [0, 1], method_list, 'RMS_AX', 'Pitch RMS Error', 'Gaussian Image Noise (pixels)', 'Pitch RMS Error (degrees)');
grid on; axis auto;
subplot(2, 3, 2)
xdrawgraph(nls, [0, 1], method_list, 'RMS_AY', 'Yaw RMS Error', 'Gaussian Image Noise (pixels)', 'Yaw RMS Error (degrees)');
grid on; axis auto;
subplot(2, 3, 3)
xdrawgraph(nls, [0, 1], method_list, 'RMS_AZ', 'Roll RMS Error', 'Gaussian Image Noise (pixels)', 'Roll RMS Error (degrees)');
grid on; axis auto;
subplot(2, 3, 4)
xdrawgraph(nls, [0, 1], method_list, 'RMS_X', '\DeltaX RMS Error', 'Gaussian Image Noise (pixels)', 'X RMS Error (um)');
grid on; axis auto;
subplot(2, 3, 5)
xdrawgraph(nls, [0, 1], method_list, 'RMS_Y', '\DeltaY RMS Error', 'Gaussian Image Noise (pixels)', 'Y RMS Error (um)');
grid on; axis auto;
subplot(2, 3, 6)
xdrawgraph(nls, [0, 1], method_list, 'RMS_Z', '\DeltaZ RMS Error', 'Gaussian Image Noise (pixels)', 'Z RMS Error (um)');
grid on; axis auto;

% -- 保存 Figure 1 --
fig1_filename = [filename_base, '_RMS_errors.fig'];
fig1_fullpath = fullfile(output_folder, fig1_filename);
saveas(fig1, fig1_fullpath);
fprintf('Figure 1 已保存至: %s\n', fig1_fullpath);


% --- 3. 绘制总的旋转和平移误差图并保存 ---
w = 800; h = 600;
fig2 = figure('position', [200, 200, w, h]); % 为 figure 指定句柄 fig2

subplot(2, 2, 1)
xdrawgraph(nls, [0, 1], method_list, 'mean_r', 'Mean Rotation Error', 'Gaussian Image Noise (pixels)', 'Rotation Error (degrees)');
grid on; axis auto;
subplot(2, 2, 2)
xdrawgraph(nls, [0, 1], method_list, 'med_r', 'Median Rotation Error', 'Gaussian Image Noise (pixels)', 'Rotation Error (degrees)');
grid on; axis auto;
subplot(2, 2, 3)
xdrawgraph(nls, [0, 1], method_list, 'mean_t', 'Mean Translation Error', 'Gaussian Image Noise (pixels)', 'Translation Error (um)');
grid on; axis auto;
subplot(2, 2, 4)
xdrawgraph(nls, [0, 1], method_list, 'med_t', 'Median Translation Error', 'Gaussian Image Noise (pixels)', 'Translation Error (um)');
grid on; axis auto;

% -- 保存 Figure 2 --
fig2_filename = [filename_base, '_total_errors.fig'];
fig2_fullpath = fullfile(output_folder, fig2_filename);
saveas(fig2, fig2_fullpath);
fprintf('Figure 2 已保存至: %s\n', fig2_fullpath);

% --- angle2dcm 函数定义 ---
% (确保这个函数在你的 MATLAB 路径中，或者直接放在脚本末尾)
% function R = angle2dcm(angle1, angle2, angle3, sequence)
%     angles = [angle1, angle2, angle3];
%     R = eul2rotm(angles, upper(sequence));
% end


function R = angle2dcm(angle1, angle2, angle3, sequence)
% angle2dcm: 将欧拉角转换为旋转矩阵（方向余弦矩阵 DCM）。
%
% 本函数是 Aerospace Toolbox 中 angle2dcm 的一个通用替代品，
% 它内部调用了 Robotics/Navigation Toolbox 中的 eul2rotm 函数。
%
% 输入:
%   angle1, angle2, angle3 - 对应于旋转序列的三个欧拉角（单位：弧度）。
%   sequence             - 旋转序列字符串，例如 'XYZ', 'ZYX', 'ZYZ' 等。
%
% 输出:
%   R                    - 3x3 的旋转矩阵。

    % eul2rotm 函数期望一个包含三个角度的向量
    angles = [angle1, angle2, angle3];
    
    % 调用 eul2rotm, 注意它使用 'ZYX' 而不是 'zyx'，所以统一大写
    R = eul2rotm(angles, upper(sequence));
end

function [angle1, angle2, angle3] = dcm2angle(R, sequence)
% dcm2angle: 将旋转矩阵（方向余弦矩阵 DCM）转换为欧拉角。
%
% 本函数是 Aerospace Toolbox 中 dcm2angle 的一个通用替代品，
% 它内部调用了 Robotics/Navigation Toolbox 中的 rotm2eul 函数。
%
% 输入:
%   R        - 3x3 的旋转矩阵。
%   sequence - 旋转序列字符串，例如 'XYZ', 'ZYX', 'ZYZ' 等。
%
% 输出:
%   angle1, angle2, angle3 - 对应于旋转序列的三个欧拉角（单位：弧度）。

    % 检查必要的工具箱是否可用
    if ~(is_toolbox_available('Robotics System Toolbox') || is_toolbox_available('Navigation Toolbox'))
        error('需要 Robotics System Toolbox 或 Navigation Toolbox 中的 rotm2eul 函数。如果没有，请使用手动实现的版本。');
    end

    % 调用 rotm2eul, 注意它使用 'ZYX' 而不是 'zyx'，所以统一大写
    angles = rotm2eul(R, upper(sequence));
    
    % 将结果分配给三个输出变量
    angle1 = angles(1);
    angle2 = angles(2);
    angle3 = angles(3);
end

% 辅助函数，用于检查工具箱是否可用
function available = is_toolbox_available(toolbox_name)
    all_toolboxes = ver;
    available = any(strcmp({all_toolboxes.Name}, toolbox_name));
end