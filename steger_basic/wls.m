clear all;close all;clc;
img=imread('./data/3.bmp');
disp(size(img));
ycc=rgb2ycbcr(img);
nimg=ycc(:,:,1);
lambda=0.1;
alpha=1.8;
diff = uint8(wlsFilter(double(nimg), lambda,alpha,double(nimg)/50));
fimg=ycbcr2rgb(cat(3,diff,ycc(:,:,2:3)));
figure,imshow(img);
figure,imshow(fimg);
figure,imshow(uint8((double(fimg)+double(img))/2)); %与原图加权叠加，保留自然感
imwrite(fimg,'./result/wls_pro.png');


%% 
clear all; close all; clc;

% 读取灰度图像
img = imread('./data/1.bmp');

% 检查图像大小
disp(size(img));

% 如果图像不是灰度图，则转换为灰度图
if size(img, 3) == 3
    img = rgb2gray(img);
end

% 将图像转换为 double 类型
nimg = double(img);

% WLS滤波参数
lambda = 0.1;
alpha = 1.8;

% 应用WLS滤波
diff = uint8(wlsFilter(nimg, lambda, alpha, nimg / 50));

% 将结果与原图进行加权叠加
fimg = uint8((double(diff) + double(img)) / 2);

% 显示原图和处理后的图像
% figure, imshow(img);
% title('Original Gray Image');
% 
% figure, imshow(diff);
% title('Filtered Image');
% 
% figure, imshow(fimg);
% title('Weighted Overlay');

% 保存处理后的图像
imwrite(fimg, './result/wls_pro.png');

