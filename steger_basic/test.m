close all;
clear;
clc;

% 读取图像信息
Xinxi = imfinfo('./data/2.bmp');%%%%%%获取图像的信息%%%%%%%%%%%%%
[image,map] = imread('./data/2.bmp');

% % img=im2uint8(rgb2gray(img));
% % 判断图像是什么类型
% if strcmp('truecolor',Xinxi.ColorType)==1 %%%图像是真彩色
%     grayImg = im2uint8(rgb2gray(image));
% elseif strcmp('indexed',Xinxi.ColorType)==1
%     grayImg = im2uint8(ind2gray(image,map));%%图像是索引
% end

redChannel = image(:, :, 1);
grayImg = redChannel;

% 1. 对图像进行小窗口的中值滤波
filteredImg = medfilt2(grayImg, [3, 3]); % 3x3 窗口

% 2. 初始化 W 和 Q
W = inf(1, 720); % 初始化为无穷大
Q = zeros(1, 720); % 初始化为0

% 逐行遍历图像
for i = 1:size(filteredImg, 1)
    row = filteredImg(i, :);
    
    % 找到大于 250 的像素点
    firstFound = false;
    for j = 1:length(row)
        if row(j) > 250
            if ~firstFound
                W(i) = j; % 第一次找到大于250的像素点
                firstFound = true;
            else
                Q(i) = j; % 后续找到大于250的像素点
            end
        end
    end
end

% 3. 计算裁剪范围
w = min(W); % W 的最小值
q = max(Q); % Q 的最大值

% 裁剪图像
cropImg = grayImg(max(1, w-30):min(size(grayImg, 1), q+30), :); 

% 显示裁剪后的图像
figure()
imshow(cropImg);
imwrite(cropImg,'./result/cropimg.png');


% 4. 伽马校正
% 设定灰度阈值和 gamma
brightness = mean(cropImg(:));
Gth = brightness; % 可根据需要调整
gamma = 0.4; % 可根据需要调整

% 对裁剪后的图像进行灰度变换
[rows, cols] = size(cropImg);
transformedImg = cropImg; % 初始化变换后的图像

for i = 1:rows
    for j = 1:cols
        G = double(cropImg(i, j)); % 当前像素值
        if G <= Gth
            % 按照公式进行灰度变换
            d = G ./ Gth;
            transformedImg(i, j) = floor(Gth * (G ./ Gth)^(1 / gamma));
        end
    end
end

% 显示变换后的图像
figure()
imshow(transformedImg);
imwrite(transformedImg,'./result/transformedimg.png');


transformedImg = medfilt2(transformedImg, [3, 3]); % 3x3 窗口

%% 
close all;
clear;
clc;
Xinxi = imfinfo('./main_body_1.png');%%%%%%获取图像的信息%%%%%%%%%%%%%
[image,map] = imread('./main_body_1.png');
redChannel = image(:, :, 1);
grayImg = redChannel;

figure()
imshow(grayImg);


% 5. 激光条纹区域分割（IVT-Otsu）
[nRows, nCols] = size(grayImg);
K = zeros(nRows, 1); % 存储每行的最佳阈值

% 统计每行的灰度直方图，计算最佳灰度阈值 K
for i = 1:nRows
    % rowHistogram = imhist(transformedImg(i, :)); % 计算当前行的直方图
    K(i) = otsuthresh(grayImg(i, :)); % 使用 Otsu 算法计算最佳阈值
end

% 统计集合 K 的直方图
% K_histogram = histcounts(K, 'Normalization', 'pdf');
% 计算集合 K 的 Otsu 阈值
kth = otsuthresh(K); 

% 分割集合 K
K0 = K(K >= kth); % 强光条行
K1 = K(K < kth); % 弱光条行

% 对 K1 重新赋值
K1(K1 < 0.4 * kth) = 0. * kth;
K1(K1 > 0.4 * kth) = 0.9 * kth;

% 初始化 K 的新版本
newK = zeros(size(K)); 

% 将 K0 和 K1 按原顺序放回 newK
newK(K >= kth) = K0; % 强光条行
newK(K < kth) = K1; % 弱光条行

% 二值化处理
binaryImg = zeros(nRows, nCols); % 初始化二值化图像
for i = 1:nRows
    if newK(i) < 0 % 检查阈值是否有效
        error('Threshold for row %d is invalid.', i);
    end
    threshold = newK(i)*255; % 从 K 中获取阈值
    binaryImg(i, :) = grayImg(i, :) > threshold; % 二值化处理
end

% 显示二值化后的图像
% figure()
% imshow(binaryImg);

binaryImg = medfilt2(binaryImg, [3, 3]); % 3x3 窗口

% imwrite(binaryImg,'./result/binaryImg.png');
figure()
imshow(binaryImg);

grayImg(~binaryImg) = 0;
figure()
imshow(grayImg);
% imwrite(grayImg,'./result/pre_pic.png');