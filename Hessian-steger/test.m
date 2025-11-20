clc
clear
image = randi([0, 255], 10, 10); % 示例图像
min_val = 100; % 示例阈值
rl = thresh(image, min_val);
disp(rl);
