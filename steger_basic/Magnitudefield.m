function [mag, phase] = Magnitudefield(dxx, dyy)
    % 计算幅度和相位
    % 参数：
    % dxx: x 方向的梯度
    % dyy: y 方向的梯度
    %
    % 返回：
    % mag: 幅度
    % phase: 相位（以度为单位）

    % 确保输入为浮点型
    dxx = double(dxx);
    dyy = double(dyy);
    
    % 计算幅度
    mag = sqrt(dxx.^2 + dyy.^2);
    
    % 计算相位
    phase = atan2(dyy, dxx) * (180 / pi);  % 使用 atan2 计算相位
    
    % 注意：相位的范围是 [-180, 180]
end
