function output = bilateralFilter(img, d, sigmaI, sigmaS)
    % img: 输入图像 (可以是灰度图或彩色图)
    % d: 邻域直径
    % sigmaI: 像素值的标准差
    % sigmaS: 空间距离的标准差

    % 转换为灰度图像（如果是彩色图像）
    if size(img, 3) == 3
        img = rgb2gray(img);
    end
    
    % 转换为双精度以提高精度
    img = double(img);
    [rows, cols] = size(img);
    
    % 预分配输出图像
    output = zeros(rows, cols);
    
    % 计算半径
    r = floor(d / 2);
    
    % 创建高斯空间权重
    [X, Y] = meshgrid(-r:r, -r:r);
    Gs = exp(-(X.^2 + Y.^2) / (2 * sigmaS^2));
    
    % 主循环
    for i = 1:rows
        for j = 1:cols
            % 定义邻域的边界
            i_min = max(i - r, 1);
            i_max = min(i + r, rows);
            j_min = max(j - r, 1);
            j_max = min(j + r, cols);
            
            % 提取邻域
            region = img(i_min:i_max, j_min:j_max);
            
            % 计算范围内的像素值差异
            diff = region - img(i, j);
            Gi = exp(-(diff.^2) / (2 * sigmaI^2)); % 高斯强度权重
            
            % 计算双边权重
            G = Gs((i_min:i_max) - (i - r) + 1, (j_min:j_max) - (j - r) + 1) .* Gi;
            
            % 归一化权重
            G = G / sum(G(:));
            
            % 计算输出像素值
            output(i, j) = sum(sum(G .* region));
        end
    end
    
    % 转换回uint8类型
    output = uint8(output);
end
