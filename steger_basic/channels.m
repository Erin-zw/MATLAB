% 读取彩色图像
img = imread('./result/image_2.png');

% 提取红色通道
redChannel = img(:, :, 1);  % 红色通道

% 创建 5x5 的移动平均滤波器
windowSize = 5;
kernel = fspecial('average', windowSize); % 创建平均滤波核

% 对红色通道应用移动平均滤波
smoothedRedChannel = imfilter(double(redChannel), kernel, 'replicate');

% 将平滑后的红色通道放回原图像中
imgSmoothed = img;  % 复制原图像
imgSmoothed(:, :, 1) = uint8(smoothedRedChannel); % 替换红色通道

% 显示原图像和处理后的图像
figure;

subplot(1, 2, 1);
imshow(img);
title('Original Image');

subplot(1, 2, 2);
imshow(imgSmoothed);
title('Smoothed Image (Red Channel)');
