function gmax = nonMaxSuppression(det, phase)
    % 非最大值抑制函数
    % 功能：
    % 对给定的边缘强度（det）和边缘方向（phase）进行非最大值抑制，保留局部最大值。
    %
    % 参数：
    % det: 边缘强度的二维矩阵
    % phase: 边缘方向的二维矩阵（单位：度）
    %
    % 返回：
    % gmax: 非最大值抑制后的边缘强度矩阵

    % 初始化输出矩阵
    gmax = zeros(size(det));

    % 将角度规范化到 0 到 360 之间
    phase(phase < 0) = phase(phase < 0) + 360;

    % 遍历每个像素点进行非最大值抑制
    for i = 2:size(gmax, 1) - 1
        for j = 2:size(gmax, 2) - 1
            current_angle = phase(i, j);  % 当前像素的方向
            current_value = det(i, j);      % 当前像素的强度
            
            % 根据角度判断邻域像素进行比较
            if (current_angle >= 337.5 || current_angle < 22.5) || ...
               (current_angle >= 157.5 && current_angle < 202.5)
                % 0度方向
                if current_value >= det(i, j + 1) && current_value >= det(i, j - 1)
                    gmax(i, j) = current_value;
                end

            elseif (current_angle >= 22.5 && current_angle < 67.5) || ...
                   (current_angle >= 202.5 && current_angle < 247.5)
                % 45度方向
                if current_value >= det(i - 1, j + 1) && current_value >= det(i + 1, j - 1)
                    gmax(i, j) = current_value;
                end

            elseif (current_angle >= 67.5 && current_angle < 112.5) || ...
                   (current_angle >= 247.5 && current_angle < 292.5)
                % 90度方向
                if current_value >= det(i - 1, j) && current_value >= det(i + 1, j)
                    gmax(i, j) = current_value;
                end

            elseif (current_angle >= 112.5 && current_angle < 157.5) || ...
                   (current_angle >= 292.5 && current_angle < 337.5)
                % 135度方向
                if current_value >= det(i - 1, j - 1) && current_value >= det(i + 1, j + 1)
                    gmax(i, j) = current_value;
                end
            end
        end
    end
end
