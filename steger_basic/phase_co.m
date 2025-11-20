%% 相位一致性方法测试
clc,close all,clear all;
img=imread('./data/1.bmp');


% Xinxi=imfinfo('./1.bmp');
% [img,map]=imread('./1.bmp');
% if strcmp('truecolor',Xinxi.ColorType)==1 %%%图像是真彩色
%     img=im2uint8(rgb2gray(img));
% elseif strcmp('indexed',Xinxi.ColorType)==1
%     img=im2uint8(ind2gray(img,map));%%图像是索引
% end

% % 设置参数
% k = 6;            % 噪声标准差
% nscale = 6;      % 过滤尺度
% mult = 2.5;      % 尺度之间的乘法因子
% norient = 6;     % 方向数
% softness = 1;  % 阈值软化程度
% 
% % 调用去噪函数
% cleanimage = noisecomp(img, k, nscale, mult, norient, softness);
% 
% % 显示去噪后的图像
% imshow(cleanimage);

phaseCong=phasecong3(img);
figure,
subplot(121),imshow(img),title('原图');
subplot(122),imshow(phaseCong),title('结果');

imwrite(phaseCong,'./result/phase.jpg');