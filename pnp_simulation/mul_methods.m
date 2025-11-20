close all;
clc;
clear;

% --- 添加必要的路径 ---
addpath others; 
addpath epnp;   % 需要EPnP
addpath SRPnP;  % 需要SRPnP
warning off;

% --- 实验参数 ---
npts = 4:1:20;   % 定义实验中使用的点的数量范围
num = 100;       % 对于每一种点数配置，重复实验的次数
nl = 2;          % 图像噪声水平

% --- 定义只包含 EPnP 和 SRPnP 的方法列表 ---
% 原始列表: {'LHM', 'EPnP', 'RPnP', 'DLS', 'OPnP','SRPnP'}
% 索引:        1      2       3      4      5       6

% EPnP 的原始索引是 2
% SRPnP 的原始索引是 6

name            = {'EPnP_GN', 'SRPnP1'};
f_handles       = {@EPnP_GN, @SRPnP1}; % 确保这两个函数句柄对应的 .m 文件在路径中, 变量名改为 f_handles 避免与焦距f冲突
marker_styles   = {'o', '*'};      % 对应原始 'o' 和 '*'
color_codes     = {'g', [1,0.502,0]}; % 对应原始 'g' 和 [1,0.502,0] (橙色)
markerface_cols = {'n', [1,0.502,0]}; % 对应原始 'n' 和 [1,0.502,0]
line_styles     = {'-', '-'};      % 对应原始 '-' 和 '-'

% 初始化结果存储矩阵，大小根据 npts
A_results = zeros(size(npts)); % 用于存储每个点数配置下的平均/中位数误差等
B_temp_errors = zeros(num,1);  % 用于临时存储单次实验中所有重复的误差

method_list = struct(...
    'name',            name, ...
    'f',               f_handles, ... % 使用 f_handles
    'mean_r',          A_results, ...
    'mean_t',          A_results, ...
    'med_r',           A_results, ...
    'med_t',           A_results, ...
    'std_r',           A_results, ...
    'std_t',           A_results, ...
    'r',               B_temp_errors, ... % B是 num x 1，每个方法在循环内部会被重置为 1 x num
    't',               B_temp_errors, ...
    'marker',          marker_styles, ...
    'color',           color_codes, ...
    'markerfacecolor', markerface_cols, ...
    'linestyle',       line_styles ...
);

% --- 实验主循环 ---
for i = 1:length(npts) % 外层循环：遍历不同的点数配置
    
    npt_current = npts(i);     % 当前实验使用的点的数量
    fprintf('npt = %d: ', npt_current);
    
    % 为每个方法重置临时误差存储 (大小为 1 x num)
    for k_method = 1:length(method_list)
        method_list(k_method).r = zeros(1,num);
        method_list(k_method).t = zeros(1,num);
    end
    
    index_fail_all_methods_for_current_npt = cell(1, length(method_list)); % 为当前npt下每个方法存储失败索引

    for j_trial = 1:num % 内层循环：对于当前的点数配置，重复 num 次实验
        
        % camera's parameters
        f_cam = 7058.82; % 焦距 (像素单位), 使用 f_cam 避免冲突
        
        % generate 3d coordinates in world space (Xw)
        XXw = [xrand(1,npt_current,[-150 150]); xrand(1,npt_current,[-150 150]); xrand(1,npt_current,[0 100])];
        % XXw = [xrand(2,npt_current,[-2 2]); zeros(1,npt_current)];

        
        % generate random camera pose (R_gt, t_gt)
        R_gt = rodrigues(randn(3,1));
        % t_gt = [rand-0.5;rand-0.5;rand*8+4];
        t_gt = [0; 0; 3000];
        
        % transform 3D points to camera coordinate system (Xc)
        Xc = R_gt * XXw + repmat(t_gt,1,npt_current);
        
        % projection to image plane
        xx_ideal = [Xc(1,:)./Xc(3,:); Xc(2,:)./Xc(3,:)] * f_cam;
        
        % add noise and normalize
        xx_noisy_pixels = xx_ideal + randn(2,npt_current) * nl;
        xx_normalized_noisy = xx_noisy_pixels ./ f_cam;
        
        % pose estimation
        for k_method = 1:length(method_list)
            current_method = method_list(k_method);
            try
                [R_est_all, t_est_all] = current_method.f(XXw, xx_normalized_noisy);
            catch ME
                fprintf('    Solver %s: internal error in trial %d! Msg: %s\n', current_method.name, j_trial, ME.message);
                if isempty(index_fail_all_methods_for_current_npt{k_method}) || ~any(index_fail_all_methods_for_current_npt{k_method} == j_trial)
                     index_fail_all_methods_for_current_npt{k_method} = [index_fail_all_methods_for_current_npt{k_method}, j_trial];
                end
                continue; % 跳过当前方法的后续处理
            end
       
            if isempty(t_est_all) || size(t_est_all,2) < 1
                fprintf('    Solver %s: no solution in trial %d!\n', current_method.name, j_trial);
                 if isempty(index_fail_all_methods_for_current_npt{k_method}) || ~any(index_fail_all_methods_for_current_npt{k_method} == j_trial)
                     index_fail_all_methods_for_current_npt{k_method} = [index_fail_all_methods_for_current_npt{k_method}, j_trial];
                end
                continue;
            end

            min_error_sum = inf;
            best_y_error = [inf; inf];
            for sol_idx = 1:size(t_est_all,2)
                if size(R_est_all,3) >= sol_idx
                    R_est_current = R_est_all(:,:,sol_idx);
                    t_est_current = t_est_all(:,sol_idx);
                    current_pose_error = cal_pose_err([R_est_current t_est_current],[R_gt t_gt]);
                    if sum(current_pose_error) < min_error_sum
                        min_error_sum = sum(current_pose_error);
                        best_y_error = current_pose_error;
                    end
                else
                     fprintf('    Warning: Mismatch in R/t solutions for %s, trial %d, sol %d\n', current_method.name, j_trial, sol_idx);
                end
            end
                       
            method_list(k_method).r(j_trial) = best_y_error(1);
            method_list(k_method).t(j_trial) = best_y_error(2);
        end % end loop for k_method

        showpercent(j_trial,num);
    end % end loop for j_trial
    fprintf('\n');
    
    % save result for the current npt_current (i-th element of npts)
    for k_method = 1:length(method_list)
        valid_indices = true(1, num);
        if ~isempty(index_fail_all_methods_for_current_npt{k_method})
            valid_indices(index_fail_all_methods_for_current_npt{k_method}) = false;
        end
        
        r_errors_current_method_npt = method_list(k_method).r(valid_indices);
        t_errors_current_method_npt = method_list(k_method).t(valid_indices);
        
        if isempty(r_errors_current_method_npt)
            fprintf('No valid trials for method %s at npt = %d.\n', method_list(k_method).name, npt_current);
            method_list(k_method).mean_r(i) = NaN;
            method_list(k_method).mean_t(i) = NaN;
            method_list(k_method).med_r(i)  = NaN;
            method_list(k_method).med_t(i)  = NaN;
            method_list(k_method).std_r(i)  = NaN;
            method_list(k_method).std_t(i)  = NaN;
        else
            method_list(k_method).mean_r(i) = mean(r_errors_current_method_npt);
            method_list(k_method).mean_t(i) = mean(t_errors_current_method_npt);
            method_list(k_method).med_r(i)  = median(r_errors_current_method_npt);
            method_list(k_method).med_t(i)  = median(t_errors_current_method_npt);
            method_list(k_method).std_r(i)  = std(r_errors_current_method_npt);
            method_list(k_method).std_t(i)  = std(t_errors_current_method_npt);
        end
    end
end % end loop for i (npts)


% --- 结果可视化 ---
yrange= [0 4]; % 根据您的误差范围调整

plot_idx= 0; w_fig= 400; h_fig= 300; % 统一变量名

figure('color','w','position',[w_fig*plot_idx,100,w_fig,h_fig]); plot_idx=plot_idx+1;
xdrawgraph(npts,yrange,method_list,'mean_r','Mean Rotation Error (EPnP vs SRPnP)',...
    'Number of Points','Rotation Error (degrees)');

figure('color','w','position',[w_fig*plot_idx,100,w_fig,h_fig]); plot_idx=plot_idx+1;
xdrawgraph(npts,yrange,method_list,'med_r','Median Rotation Error (EPnP vs SRPnP)',...
    'Number of Points','Rotation Error (degrees)');

figure('color','w','position',[w_fig*plot_idx,100,w_fig,h_fig]); plot_idx=plot_idx+1;
xdrawgraph(npts,yrange,method_list,'mean_t','Mean Translation Error (EPnP vs SRPnP)',...
    'Number of Points','Translation Error (%)');

figure('color','w','position',[w_fig*plot_idx,100,w_fig,h_fig]); plot_idx=plot_idx+1;
xdrawgraph(npts,yrange,method_list,'med_t','Median Translation Error (EPnP vs SRPnP)',...
    'Number of Points','Translation Error (%)');