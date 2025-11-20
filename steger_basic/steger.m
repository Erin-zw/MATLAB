close all;
clear;
clc;

% 暗：1 3 73 603
% 亮：2 4 14 122 485
% 读取图像信息
Xinxi = imfinfo('./morph.png');%%%%%%获取图像的信息%%%%%%%%%%%%%
[image,map] = imread('./morph.png');
[img,m] = imread('./src_crop.png');


% [rows, cols] = size(img);
% rgbImage = zeros(rows, cols, 3, 'uint8'); % 创建一个空的 RGB 图像
% rgbImage(:, :, 1) = img; % 红色通道
% rgbImage(:, :, 2) = img; % 绿色通道
% rgbImage(:, :, 3) = img; % 蓝色通道
% % img = ind2rgb(img, m);
% 

% % img=im2uint8(rgb2gray(img));
% 
% % 判断图像是什么类型
% % if strcmp('truecolor',Xinxi.ColorType)==1 %%%图像是真彩色
% %     image = im2uint8(rgb2gray(image));
% %     % img = im2uint8(rgb2gray(image));
% % elseif strcmp('indexed',Xinxi.ColorType)==1
% %     image = im2uint8(ind2gray(image,map));%%图像是索引
% %     % img = im2uint8(ind2gray(image,map));
% % end
% 
% redChannel = image(:, :, 1);
% image = redChannel;
% 
% % 计算图像的平均亮度值，根据亮度选择不同的二阶导数阈值和连通区域面积阈值
brightness = mean(image(:));
disp('图片文件的亮度值为:')
disp(brightness)
if brightness < 22
    ftt_max2 = -2;
    Size = 1000;
else 
    ftt_max2 = -2;
    Size = 3000;
end
% 
% % 删除小面积的连通区域
% mask = bwareaopen(image,Size,8); %500为自定义面积，删除小于该面积的连通区域
% image(~mask) = 0;
% imshow(image);
% 
% % 中值滤波&平滑处理
% imagedata = medfilt2(image, [6 3], 'symmetric');
% imagedata = smoothdata(imagedata, 'gaussian', 17);

% 显示原图和滤波后的图像
% figure(1)
% subplot(1, 2, 1);
% imshow(image);
% title('Original Image');
% subplot(1, 2, 2);
% imshow(imagedata);
% title('Filtered Image');

%%%%%%%%%%%%%初始参数设置%%%%%%%%%%%%
ori_m = image;
ori = double(ori_m);
% zita是高斯函数的标准差
% 较大的值会导致较平滑的滤波器，较小的值则会更敏感。
zita = 7 / sqrt(3);
h_size = 2 * ceil(3 * zita - 1) + 1;% 高斯模板大小
% h_size=15; % 自定义模板大小
h_N1 = (h_size - 1) / 2;% 滤波器的大小的一半，决定了滤波器的范围
[height, width] = size(ori);%%%%%%图像行列数
% image_1 = zeros(height,width);
yuzhi1 = brightness;%%%%%%%增加阈值判断条件，因为要处理的是白光条区域，前面黑色区域可以设定阈值跳过，从而提高速度。
% yuzhi2 = 255;
% ftt_max2 = -2;%%%%%%%%%%%%%%二阶导数gxy最大值阈值
% k = 1;
% kk = 1;
result1 = [];
result2 = [];

%%%%%%%%%提取中心点%%%%%%%%%%%%%%%%%%%%%%%

% 高斯导数滤波器计算二阶导数
% 其中hx，hy，hxx，hxy，hyy分别是对应方向导数的高斯滤波器核函数
hx = hx(zita,h_N1);
hy = hy(zita,h_N1);
hxx = hxx(zita,h_N1);
hxy = hxy(zita,h_N1);
hyy = hyy(zita,h_N1);

% 记录开始时间
tic;

for i = h_N1 + 1:height - h_N1
    for j = h_N1 + 1:width - h_N1
        if ((ori(i,j) > yuzhi1))%%%%%%%%%%%%白光条阈值判断%%%%%%%%%%%%% && (ori(i,j)<yuzhi2)
        ori_1 = [ori(i - h_N1:1:i + h_N1,j - h_N1:1:j + h_N1)]; %%%%%%%%截取原图像中的17*17的图像数据 

          gx = sum(sum(ori_1.*hx));%%%%%%%%%%%%%求这一点的一阶x偏导
          gy = sum(sum(ori_1.*hy));%%%%%%%%%%%%%%%%一阶y偏导
          gxx = sum(sum(ori_1.*hxx));%%%%%%%%%%%%%%二阶XX偏导
          gyy = sum(sum(ori_1.*hyy));%%%%%%%%%%%%%%%二阶YY偏导
          gxy = sum(sum(ori_1.*hxy)); %%%%%%%%%%%%%%二阶XY偏导

          % 非最大值抑制
          % [normal, phase] = Magnitudefield(gxx, gyy);
          % gxy = nonMaxSuppression(normal, phase);
 
          %%%%%%%%%%%%%%%%%%%%%Hessian矩阵求取%%%%%%%%%%%%%        
          H = [gxx,gxy;gxy,gyy];
          [V,D] = eig(H);%%%%%%%%%%%特征值和特征向量求取
          
%%%%%%%%%%%%%%%求取二阶方向导数的极小值%%%%%%%%%%%%%%%%%%%%%%%%%
          
if abs(D(1,1)) >= abs(D(2,2))  %%%%%%%%%%通过判断绝对最大特征值对应的特征向量
              nx_ny = V(:,1);
              fttmax = D(1,1);
          else
              nx_ny = V(:,2);
              fttmax = D(2,2);               
end

% m(k)=fttmax;%%%%%%%%%记录二阶极值，以此来设定二阶方向导数阈值%%%%%%
% k=k+1;
          nx = nx_ny(1,1);
          ny = nx_ny(2,1);

if (abs(ny / nx) < 1)&&(fttmax < ftt_max2)
        t=-(nx * gx + ny * gy)/(nx^2 * gxx + 2 * nx * ny * gxy + ny^2 * gyy);%%%%%%%%%%%%%%一阶方向导数过零点  
        
%%%%%%%%%%%%%%%当t*nx和t*ny满足[-1/2 1/2]*[-1/2 1/2]时则说明一阶方向导数过零的像素在当前像素内，而又满足二阶方向导数取到极小值，则此像素为光条中心       
if (abs(t * nx) <= 0.5)&&(abs(t * ny) <= 0.5)
    % image_1(i,j) = 255;
    % rgbImage(i,j,1) = 255;
    % rgbImage(i,j,2) = 0;
    % rgbImage(i,j,3) = 0;
    result1(end + 1) = i;%%%%%%%%%%用数组记录光条中心的像素的行数
    result2(end + 1) = j;%%%%%%%%%%用数组记录光条中心的像素的列数
    % kk=kk+1;
end
end
         end
    end
end

% 记录结束时间
toc;

%%%%%%%%%%%%%%将光条中心显示在原图像中%%%%%%%%%%%
for i = 1:(length(result1) - 1)
    image(result1(i),result2(i)) = 0;
    img(result1(i),result2(i), 1) = 255;
    img(result1(i),result2(i), 2) = 0;
    img(result1(i),result2(i), 3) = 0;
end

% figure(2)
% subplot(1,2,1);
% imshow(image_1);%%%%%%%%%%%显示提取的光条中心
% imwrite(image_1,'./result/image_2.png');
% subplot(1,2,2);
% imshow(imagedata);%%%%%%%%%与原图像对比看是否是显示的原图像的光条中心
% imwrite(image,'./result/image_3.png');

figure(3)
imshow(img);
imwrite(img,'./result/image_4.png');
