clear all;clc

imgPath = '00_IR_LEFT_1920x1200.png';
img = imread(imgPath);
 
f=fft2(im2double(img)); %FFT
F=f; %FFT频谱
T=log(F+1); %频谱对数变换
figure()
subplot(1,2,1),imshow(img),title('原始图像');
subplot(1,2,2),imshow(T,[]),title('原始图像其频谱图');


G=imnoise(img,'gaussian', 0, 0.05);%模拟均值为0方差为0.05的高斯噪声，
H=fft2(im2double(G)); %FFT
H=fftshift(H); %FFT频谱平移
T=log(abs(H)); %频谱对数变换
figure()
subplot(2,2,1), imshow(G),title('添加高斯噪声图像');
subplot(2,2,2),imshow(T, []),title('频谱图')