function linePixel = steger_n(img,w)
%采用steger算法提取光条中心
 im = double(img);
 im = im/max(im(:)); %%归一化
 bw=im2bw(im, 0.2);  %%二值化
 % imshow(bw);
 bw = bwmorph(bw, 'clean', 1);    % 去孤立点
[x0,y0]=find(bw==1);  %%找到白点坐标
sigma=w/sqrt(3);%求Hessian矩阵之前需要对图像进行高斯滤波，高斯滤波时，设置高斯方差σ<（w/√3），w是光条宽度
[Dx,Dy,Dxx,Dxy,Dyy] = Hessian2D(im,sigma);
[eigenvalue1, eigenvalue2, eigenvectorx, eigenvectory]=eig2image(Dxx, Dxy, Dyy); 
%eigenvectorx,eigenvectory:Hessian矩阵最大特征值对应的特征向量对应于光条的法线方向 
t = -(Dx.*eigenvectorx + Dy .* eigenvectory) ./...  
    (Dxx .* eigenvectorx.^2 + 2*Dxy.*eigenvectorx.*eigenvectory + Dyy.*eigenvectory.^2 );   
px = t.*eigenvectorx;  
py = t.*eigenvectory;
% & abs(px./py)<0.5 & (eigenvalue1 < 0 | eigenvalue2 < 0)
[candidateX1, candidateY1] = find(px >= -0.5 & px <= 0.5 & py >= -0.5 & py <= 0.5 & bw==1 & abs(px./py) < 0.5 & eigenvalue2 < 0 & abs(eigenvectorx ./ eigenvectory) < 0.5 );  
%判断：如果(px,py)∈[?0.5,0.5]×[?0.5,0.5]
%即一阶导数为零的点位于当前像素内，
%且(nx,ny)方向的二阶导数大于指定的阈值，
%则该点(candidataX1,candidataY1）为光条的中心点，candidataX1+px,candidataY1+py 则为亚像素坐标。
linePixel_t = [candidateX1, candidateY1];
for i=1:size(candidateX1,1)
    m1=candidateX1(i,1);
    n1=candidateY1(i,1);
    px1(i,1)=px(m1,n1);
    py1(i,1)=py(m1,n1);
    x1(i,1)=m1+px(m1,n1);
    x2(i,1)=py(m1,n1)+n1;
end
linePixel = [x1,x2];
%获得激光线像素数点坐标

% plot(x2',-x1','.');

end
