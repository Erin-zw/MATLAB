clc;
clear all;
close all;
%用边缘信息改善全局阈值设定
%Using Edges to Improve Global Thresholding
 
%%
%====================采用梯度算法改善全局阈值设定==========================
I=imread('./color_crop_img.png');
I = rgb2gray(I);
[M,N]=size(I);
%是否统计灰度值为0的像素点
g_gradient=SobelFilter(im2double(I));
% 梯度阈值
th=0;
g_T = false(M, N);
g_T=uint8(g_T);
ind=find(g_gradient>th);
g_T(ind)=1;
% imshow(g_T)
%将梯度二值图像与原图相乘
g_edge=I.*g_T;
% imshow(g_edge)
%通过Otsu算法寻找门限
L_start=1;
T=Otsu_FindThreshold(g_edge,L_start);
g=zeros(M,N);
ind=find(I>T);
g(ind)=1;
g=uint8(g).*I;
imshow(g)