function [newing] = newing(img)

% 应用双边滤波
gray = bilateralFilter(img, 15, 120, 100);

threshold_low = 50;
threshold_high = 255;
binary = gray > threshold_low; % 应用阈值操作
binary = uint8(binary) * 255; % 将逻辑值转换为0和255

% 假设 binary 是二值图像
[contours, ~] = bwboundaries(binary, 'noholes');
% contours 是一个细胞数组，每个元素包含一个轮廓的坐标
areas = cellfun(@(c) polyarea(c(:,1), c(:,2)), contours); % 计算每个轮廓的面积
% 找到最大面积的索引
[maxArea, max_idx] = max(areas);

% 创建一个与 binary 相同大小的全零掩膜
mask = zeros(size(binary), 'uint8'); 

inverted_binary_image = gray <= threshold_high; % 应用阈值操作
inverted_binary_image = uint8(inverted_binary_image) * 255; % 将逻辑值转换为0和255

% 使用 fill 函数绘制填充轮廓
contour_to_draw = contours{max_idx}; % 获取最大轮廓
mask = poly2mask(contour_to_draw(:,1), contour_to_draw(:,2), size(mask, 1), size(mask, 2));



% 假设 img 是输入图像，mask 和 inverted_binary_image 是二值掩膜

% 使用 mask 应用掩膜
newimg = bsxfun(@times, img, cast(mask, 'like', img)); 
imshow(newimg);
% 使用 inverted_binary_image 进一步应用掩膜
newimg = bsxfun(@times, newimg, cast(inverted_binary_image, 'like', newimg));

end

