close all;
clear;
clc;

folderPath = 'C:\Users\duoleimu\Desktop\data\continueshoot'; % 设置文件夹路径
fileList = dir(fullfile(folderPath, '*.bmp')); % 获取所有.bmp文件
brightnessValues = zeros(length(fileList), 1); % 初始化亮度值数组

for k = 1:length(fileList)
    imagePath = fullfile(folderPath, fileList(k).name); % 获取每张图像的完整路径
    image = imread(imagePath); % 读取图像
    brightness = mean(image(:)); % 计算亮度值
    brightnessValues(k) = brightness; % 存储亮度值
    disp(['图像: ', fileList(k).name, ' 的亮度值为: ', num2str(brightness)]); % 输出亮度值
end

[maxBrightness, maxIndex] = max(brightnessValues); % 找到最大亮度值
[minBrightness, minIndex] = min(brightnessValues); % 找到最小亮度值

disp(['最大亮度图像: ', fileList(maxIndex).name, ' 的亮度值为: ', num2str(maxBrightness)]);
disp(['最小亮度图像: ', fileList(minIndex).name, ' 的亮度值为: ', num2str(minBrightness)]);

% 排序亮度值并获取索引
[sortedBrightness, sortedIndices] = sort(brightnessValues);
n = length(sortedBrightness);

% 找到中间位置的索引
if mod(n, 2) == 0
    % 偶数个图像，取中间两个
    midIndices = sortedIndices(n/2:n/2 + 1);
else
    % 奇数个图像，取中间一个
    midIndices = sortedIndices(ceil(n/2));
end

% 输出中间亮度值的图像
disp('中间亮度图像:');
for i = 1:length(midIndices)
    disp(['图像: ', fileList(midIndices(i)).name, ' 的亮度值为: ', num2str(brightnessValues(midIndices(i)))]);
end