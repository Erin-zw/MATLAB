close all;
clear;
clc;

img = imread('./output.png'); % 请替换为你的图像文件名
crop_img = imread("./color_crop_img.png");
w = 4;
linePixel = steger_n(img, w);
% linePixel2 = steger_n(img, 7);
% imshow(img);

% 创建一个空白图像，用0初始化
[rows, cols] = size(img);
blankImage = zeros(rows, cols);


for i = 1:size(linePixel, 1)
        x = round(linePixel(i, 1));  % 获取亚像素的 x 坐标，取整
        y = round(linePixel(i, 2));  % 获取亚像素的 y 坐标，取整

        if x > 0 && x <= rows && y > 0 && y <= cols
            blankImage(x, y) = 255;  % 在空白图像上标记为白色
        end
end

mask = bwareaopen(blankImage,60,8); %500为自定义面积，删除小于该面积的连通区域
blankImage(~mask) = 0;

% for i = 1:size(linePixel2, 1)
%         x = round(linePixel2(i, 1));  % 获取亚像素的 x 坐标，取整
%         y = round(linePixel2(i, 2));  % 获取亚像素的 y 坐标，取整
% 
%         if x > 0 && x <= rows && y > 0 && y <= cols
%             blankImage(x, y) = 255;  % 在空白图像上标记为白色
%         end
% end

% mask = bwareaopen(blankImage,50,8); %500为自定义面积，删除小于该面积的连通区域
% blankImage(~mask) = 0;

[row, col] = find(blankImage == 255); % 获取对应点的行和列

if size(crop_img, 1) == size(blankImage, 1) && size(crop_img, 2) == size(blankImage, 2)
    for i = 1:length(row)
        crop_img(row(i), col(i), 1) = 255; % 设置红色通道为255
        crop_img(row(i), col(i), 2) = 0;   % 设置绿色通道为0
        crop_img(row(i), col(i), 3) = 0;   % 设置蓝色通道为0
    end
else
    disp('二值图像和彩色图像的尺寸不匹配。');
end


figure;
imshow(crop_img, []);