function newimg = embody(img)
    % 二值化
    bilateralFilter = imbilatfilt(img, 15, 120);  % 高斯双边滤波

    gray = rgb2gray(bilateralFilter);  % 转为灰度图

    % 设定阈值
    threshold_low = 20;
    threshold_high = 255;

    % 对图像进行二值化处理
    binary = gray > threshold_low;  % 简单的二值化处理

    % 选取最大面积的轮廓
    [contours, ~] = bwconncomp(binary);  % 查找连通区域
    stats = regionprops(contours, 'Area');  % 计算区域属性

    areas = [stats.Area];  % 获取面积数组
    [~, max_idx] = max(areas);  % 找到最大面积索引

    % 创建掩膜
    mask = zeros(size(binary), 'uint8');
    mask(bwselect(binary, round(stats(max_idx).Centroid(1)), round(stats(max_idx).Centroid(2)))) = 1;  % 生成掩膜

    inverted_binary_image = gray < threshold_high;  % 反转二值图像

    % 进行位运算
    newimg = bitand(img, img, 'uint8', mask);
    newimg = bitand(newimg, newimg, 'uint8', inverted_binary_image);

end
