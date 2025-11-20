function XXw = define_target_3d(do_visualization)
% DEFINE_TARGET_A - 创建“三段式垂直靶标”的16点3D模型
%
% 【已修正为ID与坐标严格对应的版本】
% 坐标系: 标准右手系 (+X右, +Y上, +Z外)
% 原点: 位于b部分的中间点 (ID 11) 的投影上，但Z=0。

    if nargin < 1, do_visualization = false; end

    d_internal = 30;
    d_external = 100;
    h = 40;

    XXw = zeros(16, 3);

    % --- b部分 (ID 10-12): Z=h, 位于Y轴上 ---
    XXw(11, :) = [0,           0, h];
    XXw(10, :) = [0,  d_internal, h];
    XXw(12, :) = [0, -d_internal, h];

    % --- a部分 (ID 1-9): Z=0, 位于+Y方向 (上方) ---
    % 【核心修正】: 手动赋值，确保ID与物理位置严格对应
    center_y_a = d_internal + d_external;
    % 第一行 (ID 1, 2, 3)
    XXw(1, :) = [-d_internal, center_y_a + d_internal, 0];
    XXw(2, :) = [          0, center_y_a + d_internal, 0];
    XXw(3, :) = [ d_internal, center_y_a + d_internal, 0];
    % 第二行 (ID 4, 5, 6)
    XXw(4, :) = [-d_internal, center_y_a, 0];
    XXw(5, :) = [          0, center_y_a, 0];
    XXw(6, :) = [ d_internal, center_y_a, 0];
    % 第三行 (ID 7, 8, 9)
    XXw(7, :) = [-d_internal, center_y_a - d_internal, 0];
    XXw(8, :) = [          0, center_y_a - d_internal, 0];
    XXw(9, :) = [ d_internal, center_y_a - d_internal, 0];

    % --- c部分 (ID 13-16): Z=0, 位于-Y方向 (下方) ---
    center_y_c = -d_internal - d_external;
    XXw(14, :) = [          0, center_y_c, 0];
    XXw(13, :) = [-d_internal, center_y_c, 0];
    XXw(15, :) = [ d_internal, center_y_c, 0];
    XXw(16, :) = [          0, center_y_c - d_internal, 0];
    
    if do_visualization
        % ... (可视化代码保持不变，它会正确显示新坐标)
        figure('Name', '3D Target Model (Corrected IDs)');
        % ... 绘制代码 ...
    end
end