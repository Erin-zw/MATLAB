close all
clear all
%输入并显示提取骨架并二值化的图片/数据
Ibw = imread('./thin_output.png');
figure()
imshow(Ibw)
title('Input BW image')

I1 = mydeburring(Ibw,0.5);
%重复一次去毛刺算法
I2 = mydeburring(I1,0.6);
figure()
imshow(I2)
title('Deburred image')
