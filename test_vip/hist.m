close all
clear all
clc

% 读取灰度图像
img = imread('00_IR_LEFT_1920x1200.png');  % 请确保此路径下有图像文件，或使用合适的图像路径

% 显示原始灰度图像
figure;
imshow(img);
title('Original Grayscale Image');

% 绘制原始图像的灰度直方图
figure;
imhist(img);
title('Histogram of Original Image');

% 对图像进行直方图均衡化
img_equalized = histeq(img);

% 显示均衡化后的灰度图像
figure;
imshow(img_equalized);
title('Equalized Grayscale Image');

% 绘制均衡化后的图像的灰度直方图
figure;
imhist(img_equalized);
title('Histogram of Equalized Image');
