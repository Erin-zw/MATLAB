clc ; clear all;
I = imread("diffImage.png");
fc = imread("dilatedImageA.png");
[a,b]=size(I);
figure(1);
imshow(I);
title('原图');
pif=I;

 
%******检测与直线相交的圆边缘**********
fc1=edge(fc,'canny'); %用Canny算子进行边缘检测
figure(6);
imshow(fc1);
title('圆边缘图');
imwrite(fc1,'圆边缘图.bmp');
 
%检测边缘是否与直线相交

for i=6:a-5 %检测边缘是否与直线相交
    for j=6:b-5
        if fc1(i,j)==1
            s=0;
            for m=1:1
                if I(i-m,j-m)==255||I(i+m,j-m)==255||I(i-m,j+m)==255||I(i+m,j+m)==255
                    s=1;
                end
            end
            if s==0
                fc1(i,j)=0;
            end
        end
    end
end

figure(7);
imshow(fc1);
title('相交圆边缘');
imwrite(fc1,'相交圆边缘图.bmp');
 
%******找到相交边缘圆**********
for i=1:a
    for j=1:b
        if fc(i,j)==255
            s=0;
            radius=1;
            for m=max(1,i-radius):min(a,i+radius)
                for n=max(1,j-radius):min(b,j+radius)
                    if ((m-i)^2+(n-j)^2<=radius^2)&&(fc1(m,n)==1)
                        s=1;
                        break;
                    end
                end
            end
            if s==0
                fc(i,j)=0;
            end
        end
    end
end
 
figure(8);
imshow(fc);
title('相交圆');
imwrite(fc,'相交圆图.bmp');
 
%******合并相交圆与线**********
for i=1:a
    for j=1:b
        if fc(i,j)==255
            I(i,j)=255;
        end
    end
end
figure(9);
imshow(I);
title('需要找中心线的部分');
imwrite(I,'需要找中心线的部分.bmp');
 
%******提取中心线**********
I = bwmorph(I,'thin',20);%生成的I为逻辑数
figure(10);
imshow(I);
title('提取的中心线');
imwrite(I,'提取的中心线.bmp');
 
%******合并中心线与原图，中心线置红**********
for i=1:a
    for j=1:b
        q=pif(i,j);
        pifs(i,j,1)=q;
        pifs(i,j,2)=q;
        pifs(i,j,3)=q;
        if  I(i,j)==1
            pifs(i,j,1)=255;
            pifs(i,j,2)=0;
            pifs(i,j,3)=0;
        end
    end
end
 
figure(11);
imshow(pifs);
title('最终图');
imwrite(pifs,'最终图.bmp');