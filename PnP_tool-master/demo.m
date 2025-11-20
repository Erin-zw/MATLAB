close all;
clc;
clear;

addpath SRPnP;
addpath epnp;


% 相机内参
width = 640;
height= 480;
f = 800;
npt = 4;
nl = 2;

% 生成随机3D点
Xc= [xrand(1,npt,[-2 2]); xrand(1,npt,[-2 2]); xrand(1,npt,[4 8])];  % 相机坐标系下的三维点坐标，npt是点数
t= mean(Xc,2);  % 计算3D点的均值作为平移向量
R= rodrigues(randn(3,1)); % 生成一个随机旋转矩阵
XXw= inv(R)*(Xc-repmat(t,1,npt));  % 得到世界坐标系下的三维坐标

xx= [Xc(1,:)./Xc(3,:); Xc(2,:)./Xc(3,:)]*f;  % 得到二维图像坐标
xxn= xx+randn(2,npt)*nl;  % 加噪声，nl是噪声值
xxn= xxn./f;  % 归一化

%% 使用SRPnP1算法计算位姿误差

xx = xx./f;
[R, t] = SRPnP1(XXw,xx);
[R1, t1]= SRPnP1(XXw,xxn);
error = inf;
for jjj = 1:size(R1,3)
    tempy = cal_pose_err([R1(:,:,jjj),t1(:,jjj)],[R t]);
    if sum(tempy) < error
        y = tempy;
        error = sum(tempy);
    end
end

fprintf("srpnp算法的误差为：%.2f\n", error);

%% 使用EPnP算法计算位姿误差
[R, t] = EPnP_GN(XXw,xx);
[R1, t1] = EPnP_GN(XXw,xxn); 
error = inf;
for jjj = 1:size(R1,3)
    tempy = cal_pose_err([R1(:,:,jjj),t1(:,jjj)],[R t]);
    if sum(tempy) < error
        y = tempy;
        error = sum(tempy);
    end
end
fprintf("epnp算法的误差为：%.2f\n", error);

%%
close all;
clc;
clear;
xx = [2985, 5081, 2997, 5544, 4148; 1688, 1690, 2797, 2757, 673];
XXw = [0, 0, 150, 150, 0;
       0, 200, 0, 200, 100;
       0, 0, 0, 0, 105];
[R, t] = SRPnP(XXw,xx);
%% 
close all;
clc;
clear;

addpath SRPnP;
addpath others;
addpath epnp;
addpath RDLT;

%inliers-3D points
U = [0, 0, 150, 150;
     0, 200, 0, 200;
     0, 0, 0, 0];

%inliers-2D points
u = [2985, 5081, 2997, 5544; 
    1688, 1690, 2797, 2757];

K = [6800.7, 0, 3065.8;
     0, 6798.1, 1667.6;
     0, 0, 1];

%normalize 2D points
uu = K\[u;ones(1,size(u,2))];
uu = uu(1:2,:);

%estimate camera pose using SRPnP
[R, t] = SRPnP1(U,uu);

