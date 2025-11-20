function XXw = define_target_A(do_visualization)
% DEFINE_TARGET_A - 创建“三段式垂直靶标”的14点3D模型
%
% 最终坐标系定义:
%   - 原点: 位于b部分的中间点 (ID 6)。
%   - +Y轴: 指向下方 (从a部分朝向c部分)。
%   - +Z轴: 指向靶标内部 (远离相机)。
%   - +X轴: 指向左侧 (根据右手定则)。
%
% Inputs:
%   do_visualization (optional): 布尔值，如果为true，则绘制3D模型。
%                                默认值为 false。
%
% Output:
%   XXw: 14x3 矩阵，存储14个点的3D世界坐标 (单位: mm)

    % --- 处理可选输入参数 ---
    if nargin < 1
        % 如果调用函数时没有提供参数，则默认为不进行可视化
        do_visualization = false;
    end

    % --- 在坐标系中直接计算每个点的3D坐标 ---
    XXw = zeros(14, 3);

    % a部分 (ID 1-3): 位于-Y方向 (上方)
    XXw(1, :) = [0, -100, 50];
    XXw(2, :) = [0,  -80, 50];
    XXw(3, :) = [0,  -60, 50];

    % b部分 (ID 4-8): 沿着Y轴排列 (+Y向下)
    XXw(4, :) = [  0, -20, 0];  
    XXw(5, :) = [-20,   0, 0];
    XXw(6, :) = [  0,   0, 0]; % 原点
    XXw(7, :) = [ 20,   0, 0];
    XXw(8, :) = [  0,  20, 0]; % 修正：将原先的(20,20,0)改为(0,20,0)以保持对称性，如果需要非对称请改回

    % c部分 (ID 9-14): 位于+Y方向 (下方)，且有50mm深度
    XXw(9, :)  = [  0,  80, 50]; 
    XXw(10, :) = [-30, 100, 50];
    XXw(11, :) = [-10, 100, 50]; 
    XXw(12, :) = [ 10, 100, 50]; 
    XXw(13, :) = [ 30, 100, 50]; 
    XXw(14, :) = [  0, 120, 50]; 
    
    %% =====================================================================
    %  可视化部分
    %  =====================================================================
    if do_visualization
        
        % --- 创建新图形窗口 ---
        figure('Name', '3D Target Model Visualization', 'Color', 'w');
        hold on;
        
        % --- 定义各部分的索引和颜色 ---
        idx_a = 1:3;
        idx_b = 4:8;
        idx_c = 9:14;
        color_a = [0.8500, 0.3250, 0.0980]; % 橙色
        color_b = [0, 0.4470, 0.7410];      % 蓝色
        color_c = [0.4660, 0.6740, 0.1880]; % 绿色
        
        % --- 分组绘制散点 ---
        h1 = scatter3(XXw(idx_a, 1), XXw(idx_a, 2), XXw(idx_a, 3), 80, color_a, 'filled');
        h2 = scatter3(XXw(idx_b, 1), XXw(idx_b, 2), XXw(idx_b, 3), 80, color_b, 'filled');
        h3 = scatter3(XXw(idx_c, 1), XXw(idx_c, 2), XXw(idx_c, 3), 80, color_c, 'filled');
        
        % --- 为每个点添加ID标签 ---
        for i = 1:size(XXw, 1)
            % 在每个点的旁边添加文本，'  '用于制造一点偏移量
            text(XXw(i,1), XXw(i,2), XXw(i,3), sprintf('  %d', i), 'FontSize', 12, 'Color', 'k');
        end
        
        % --- 绘制连接线以显示结构 ---
        plot3(XXw(idx_a, 1), XXw(idx_a, 2), XXw(idx_a, 3), ':', 'Color', color_a, 'LineWidth', 1.5);
        % b部分连接成十字
        plot3(XXw([4,6,8], 1), XXw([4,6,8], 2), XXw([4,6,8], 3), ':', 'Color', color_b, 'LineWidth', 1.5);
        plot3(XXw([5,6,7], 1), XXw([5,6,7], 2), XXw([5,6,7], 3), ':', 'Color', color_b, 'LineWidth', 1.5);
        % c部分连接
        plot3(XXw([10,11,12,13], 1), XXw([10,11,12,13], 2), XXw([10,11,12,13], 3), ':', 'Color', color_c, 'LineWidth', 1.5);
        plot3(XXw([9,11], 1), XXw([9,11], 2), XXw([9,11], 3), ':', 'Color', color_c, 'LineWidth', 1.5);
        plot3(XXw([12,14], 1), XXw([12,14], 2), XXw([12,14], 3), ':', 'Color', color_c, 'LineWidth', 1.5);
        
        % --- 绘制坐标系 ---
        axis_length = 50; % 坐标轴箭头的长度
        quiver3(0, 0, 0, axis_length, 0, 0, 'r', 'LineWidth', 2, 'MaxHeadSize', 0.5);
        quiver3(0, 0, 0, 0, axis_length, 0, 'g', 'LineWidth', 2, 'MaxHeadSize', 0.5);
        quiver3(0, 0, 0, 0, 0, axis_length, 'b', 'LineWidth', 2, 'MaxHeadSize', 0.5);
        text(axis_length, 0, 0, ' X', 'Color', 'r', 'FontWeight', 'bold', 'FontSize', 14);
        text(0, axis_length, 0, ' Y', 'Color', 'g', 'FontWeight', 'bold', 'FontSize', 14);
        text(0, 0, axis_length, ' Z', 'Color', 'b', 'FontWeight', 'bold', 'FontSize', 14);

        % --- 图形美化 ---
        title('3D Model of Target A', 'FontSize', 16, 'FontWeight', 'bold');
        xlabel('X-axis (mm)', 'FontSize', 12);
        ylabel('Y-axis (mm)', 'FontSize', 12);
        zlabel('Z-axis (mm)', 'FontSize', 12);
        grid on;
        axis equal; % 保证XYZ轴比例相同，防止图形失真
        view(-45, 25); % 设置一个较好的初始观察视角
        legend([h1, h2, h3], {'Part a', 'Part b (Origin)', 'Part c'}, 'Location', 'northeast');
        hold off;
        
    end % 结束 if do_visualization
    
end % 结束函数