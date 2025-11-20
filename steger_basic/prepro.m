close all;
clear;
clc;

% 读取彩色图像
img = imread('./data/1.bmp'); % 请替换为你的图像路径

% 提取红色通道
redChannel = img(:, :, 1); % 红色通道在 RGB 图像中是第一个通道

% 将红色通道转换为灰度图像
% 这里简单地使用红色通道的值作为灰度值
grayImage = redChannel; % 因为红色通道本身就是灰度值

% 显示结果
% imshow(grayImage);
% title('红色通道的灰度化图像');

[newing] = newing(grayImage);






