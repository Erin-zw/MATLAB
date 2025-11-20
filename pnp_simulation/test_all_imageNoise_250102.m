% ************图像噪声的影响*************
close all;
clc;
clear;

addpath epnp;
addpath SRPnP;

rng(2) % 随机数种子
% 控制变量
nls= 0:0.01:0.1;
num= 1000;

% 绘图初始化
A= zeros(size(nls));
B= zeros(num,1);
C = zeros(1,length(nls));
D = zeros(1,num);
name= {'BA', 'circle'};
f= {@test, @test};
marker= {'o', '*'};
color= {'b', 'r'};
markerfacecolor=  {'n','n'};
linestyle= {'-','-'}; 

% method_list= struct('mean_r', A, 'mean_t', A,'med_r', A, 'med_t', A, ...
%     'std_r', A, 'std_t', A, 'r', B, 't', B,'marker', marker, ...
%     'color', color, 'markerfacecolor', markerfacecolor, 'linestyle', linestyle);

method_list= struct('name', name, 'f', f, 'mean_r', A, 'mean_t', A,...
    'med_r', A, 'med_t', A, 'std_r', A, 'std_t', A, 'r', B, 't', B,...
    'mean_AX', A,'mean_AY', A,'mean_AZ', A,'mean_X', A,'mean_Y', A,'mean_Z', A,...
    'RMS_AX', C,'RMS_AY', C,'RMS_AZ', C, 'RMS_X', C,'RMS_Y', C,'RMS_Z', C,...
    'delta_AX', D, 'delta_AY', D,'delta_AZ', D,'delta_X', D,'delta_Y', D,'delta_Z', D,...
    'marker', marker, 'color', color, 'markerfacecolor', markerfacecolor, 'linestyle', linestyle);

% experiments
for i= 1:length(nls)
    
    nl= nls(i);
    fprintf('nl = %.2f: ',nl);
    
    index_fail = [];
    for j= 1:num
        %% 参考相机到测量相机的标定
        % 参考相机内参
%         width_ref= 2448;    %ccd的尺寸
%         height_ref= 2048;
        width_ref = 5120; 
        height_ref = 5120;

        dis0_ref = 0;  % 控制点距离参考相机最近的距离mm
        dis1_ref = 30; % 控制点距离参考相机最远的距离mm
        dis_ref = dis1_ref;   % 参考相机到平面靶标的距离mm
        kr_ref = 0.01;     %最远距离放大倍数mm/pixel
        F_ref = dis1_ref/kr_ref;  %等效焦距
        K_ref = [F_ref,0,width_ref/2;0,F_ref,height_ref/2;0,0,1];
        dis_x = kr_ref*width_ref;  % 最远距离的视场mm
        dis_y = kr_ref*height_ref;
       
        % 各组件的安装关系
        % 电机平台坐标系到靶标坐标系的位姿（即二者的安装关系）
        Ax_ele2plane = 0;  % 单位度
        Ay_ele2plane = 0;
        Az_ele2plane = 0;
        R_e2p = angle2dcm(Ax_ele2plane*pi/180,Ay_ele2plane*pi/180,Az_ele2plane*pi/180, 'XYZ');

        x_ele2plane = 0;  % 单位mm
        y_ele2plane = 0;
        z_ele2plane = 1;  % 1
        t_e2p = [x_ele2plane;y_ele2plane;z_ele2plane];
        G_e2p_t0 = [[R_e2p,t_e2p];[0 0 0 1]];
        
        % 参考相机到靶标的初始位姿
        Ax_refCam2plane = 0;  % 单位度
        Ay_refCam2plane = 0; 
        Az_refCam2plane = 0;
        R_ref2p = angle2dcm(Ax_refCam2plane*pi/180,Ay_refCam2plane*pi/180,Az_refCam2plane*pi/180, 'XYZ');

        x_refCam2plane = 0;  % 单位mm
        y_refCam2plane = 0;
        z_refCam2plane= -30;
        t_ref2p = [x_refCam2plane;y_refCam2plane;z_refCam2plane];
        G_ref2p_t0 = [[R_ref2p,t_ref2p];[0 0 0 1]];

        % 搜索相机到参考相机的位姿
        Ax_search2ref = 0;
        Ay_search2ref = 0;
        Az_search2ref = 0;
        R_search2ref = angle2dcm(Ax_search2ref*pi/180,Ay_search2ref*pi/180,Az_search2ref*pi/180, 'XYZ');

        x_search2ref = 0;  % 单位mm
        y_search2ref = 0;
        z_search2ref = 100;
        t_search2ref = [x_search2ref;y_search2ref;z_search2ref];
        G_search2ref = [[R_search2ref,t_search2ref];[0 0 0 1]];

        % 测量相机到电机平台的位姿
        Ax_meaCam2ele = 90;  % 单位度
        Ay_meaCam2ele = 0;
        Az_meaCam2ele = 90;
        R_mea2ele = angle2dcm(Ax_meaCam2ele*pi/180,Ay_meaCam2ele*pi/180,Az_meaCam2ele*pi/180, 'XYZ');

        x_meaCam2ele = 0;  % 单位mm
        y_meaCam2ele = 0;
        z_meaCam2ele = 10;  % 10
        t_mea2ele = [x_meaCam2ele;y_meaCam2ele;z_meaCam2ele];
        G_mea2ele_t0 = [[R_mea2ele,t_mea2ele];[0 0 0 1]];

        % 电机平台发生位姿变化 t0->t1
        pitch_Angle = 0;  % 单位度
        yaw_Angle = 30;
        roll_Angle = 30;
        Ax1 = pitch_Angle*2*(rand()-0.5);  % 俯仰，单位度
        Ay1 = yaw_Angle*2*(rand()-0.5);  % 偏航
        Az1 = roll_Angle*2*(rand()-0.5);  % 滚转
        delta_R = angle2dcm(Ax1*pi/180,Ay1*pi/180,Az1*pi/180, 'XYZ');

        X_dis = 1; Y_dis = 1; Z_dis = 1; 
        x1 = X_dis*2*(rand()-0.5) ;    %单位mm
        y1 = Y_dis*2*(rand()-0.5) ;
        z1 = Z_dis*2*(rand()-0.5) ;
        delta_tc = [x1;y1;z1];       
        delta_t = -delta_R * delta_tc;
        G_delta_ele = [delta_R,delta_t;0,0,0,1];  % 电机平台t0->t1
        G_delta_plane = G_e2p_t0*G_delta_ele/G_e2p_t0;  % 平面靶标t0->t1
%         G_delta_meaCam = G_mea2ele_t0 \ G_delta_ele * G_mea2ele_t0;  % 测量相机t0->t1
        G_ref2p_t1 = G_delta_plane * G_ref2p_t0;            % 运动后参考相机到靶标坐标系的位姿
        
        % 靶标坐标系下的三维点坐标
        squareSize = 2; % 相邻控制点的间距，单位mm
        % 靶标的行和列数
        numRows = 22;
        numCols = 21;
        npt= numRows*numCols;            %标志点的个数
        % 控制点在靶标坐标系下的三维坐标
        XXw = [];
        for flag_row = 1:numRows
            for flag_col = 1:numCols
                % 计算每个角点的世界坐标
                x = (flag_row - 1) * squareSize - (numRows-1)*squareSize/2;
                y = (flag_col - 1) * squareSize - (numCols-1)*squareSize/2;
                z = 0;
                % 添加到坐标矩阵
                XXw = [XXw; x, y, z];
            end
        end
        % 图像坐标
%         XXc_t0 = G_ref2p_t0\[XXw';ones(1,npt)];
%         xx_t0 = [XXc_t0(1,:)./XXc_t0(3,:); XXc_t0(2,:)./XXc_t0(3,:)]*F_ref;
%         xx_t0(1,:) = xx_t0(1,:) + K_ref(1,3);
%         xx_t0(2,:) = xx_t0(2,:) + K_ref(2,3);
%         xxn_t0 = xx_t0+randn(2,npt)*nl;
%         xxn_norm_t0 = [xxn_t0(1,:)-K_ref(1,3); xxn_t0(2,:)-K_ref(2,3)]/F_ref;

        XXc_t1 = G_ref2p_t1\[XXw';ones(1,npt)];
        xx_t1 = [XXc_t1(1,:)./XXc_t1(3,:); XXc_t1(2,:)./XXc_t1(3,:)]*F_ref;
        xx_t1(1,:) = xx_t1(1,:) + K_ref(1,3);
        xx_t1(2,:) = xx_t1(2,:) + K_ref(2,3);
        xxn_t1 = xx_t1+randn(2,npt)*nl;
%         xxn_t1 = xx_t1+xrand(2,npt,[-1 1])*nl;
        xxn_norm_t1 = [xxn_t1(1,:)-K_ref(1,3); xxn_t1(2,:)-K_ref(2,3)]/F_ref;
        
%         [R1,t1] = EPnP_planar(XXw',xxn_norm_t0);  % 靶标到参考相机的变换
        [R2,t2] = EPnP(XXw',xxn_norm_t1);  % 靶标到参考相机的变换
%         [Rref_t0,tref_t0] = select_optimal(XXw',xxn_t0, R1,t1, K);
%         [Rref_t0_ls,tref_t0_ls] = CalPose_PnP_ls(XXw', xxn_t0, K,Rref_t0,tref_t0);
%         G_p2ref_t0 = inv(G_ref2p_t0);
        [Rref_t1, tref_t1] = bundleAdjustment(XXw, xxn_t1', K_ref, R2, t2);
        % [Rref_t1,tref_t1] = select_optimal(XXw',xxn_t1, R2,t2, K_ref);
%         [Rref_t1_ls,tref_t1_ls] = CalPose_PnP_ls(XXw', xxn_t1, K_ref,Rref_t1,tref_t1);
%          G_p2ref_t1 = [Rref_t1_ls,tref_t1_ls;0,0,0,1];
        % 靶标到参考相机的位姿
        G_p2ref_t1 = [Rref_t1,tref_t1;0,0,0,1];
        % 电机平台到参考相机的位姿
        G_ele2ref_t1 = G_p2ref_t1*G_e2p_t0;
        
        %% 探头到测量相机的标定
        % 测量相机内参
%         width= 2448;    %ccd的尺寸
%         height= 2048;
%         width = 5496;
%         height = 3672;
        width = 5120; 
        height = 5120;
% width = 4000; 
%         height = 4000;
        dis0 = 1000;  % 控制点距离测量相机最近的距离mm
        dis1 = 1000; % 控制点距离测量相机最远的距离mm
        dis = 3000.0;   % 扫描仪距离测量相机的距离mm
        kr = 0.05;     %最近距离放大倍数0.05mm/pixel
        F= dis0/kr;  %等效焦距
        K = [F,0,width/2;0,F,height/2;0,0,1];
        dis_x = kr*width;  % 最远距离的视场mm
        dis_y = kr*height;
        
        % 探针到探头
        Ax_pt2scan = 90;  % 单位度
        Ay_pt2scan = 0;
        Az_pt2scan = 0;
        R_pt2scan = angle2dcm(Ax_pt2scan*pi/180,Ay_pt2scan*pi/180,Az_pt2scan*pi/180, 'XYZ');

        x_pt2scan = 0;  % 单位mm
        y_pt2scan = 0;
        z_pt2scan = 10;  % 10
        t_pt2scan = [x_pt2scan;y_pt2scan;z_pt2scan];
        G_pt2scan = [[R_pt2scan,t_pt2scan];[0 0 0 1]];
        % 随机生成探头坐标系到测量相机坐标系的位姿
        R = rodrigues(randn(3,1));  

%         pitch_Angle = 10;  % 单位度
%         yaw_Angle = 10;
%         roll_Angle = 10;
%         Ax = pitch_Angle*2*(rand()-0.5);  % 俯仰，单位度
%         Ay = yaw_Angle*2*(rand()-0.5);  % 偏航
%         Az = roll_Angle*2*(rand()-0.5);  % 滚转
%         R = angle2dcm(Ax*pi/180,Ay*pi/180,Az*pi/180);

%         xc = 2*(rand()-0.5)*xView*1/3;  % 让控制点生成在2/3视场中
%         yc = 2*(rand()-0.5)*yView*1/3;
%         t = [xc;yc;zc];
        npt = 10;
        % 在测量相机坐标系下生成控制点三维坐标
        % 控制点分布在边长为250mm的立方体中
        Xc= zeros(3, npt);
        for p= 1:npt
%             Xc(1, p) = xrand(1,1,[t(1)-125 t(1)+125]);
%             Xc(2, p) = xrand(1,1,[t(2)-125 t(2)+125]);
%             Xc(3, p) = xrand(1,1,[t(3)-125 t(3)+125]);
            zc =  xrand(1,1,[dis-125 dis+125]);
            xView = dis_x*zc/dis1;  % 限定视场
            yView = dis_y*zc/dis1; 
%             Xc(1, p) = 2*(rand()-0.5)*xView*1/2;
%             Xc(2, p) = 2*(rand()-0.5)*yView*1/2;
            Xc(1, p) = 2*(rand()-0.5)*125;
            Xc(2, p) = 2*(rand()-0.5)*125;
% Xc(1, p) = 2*(rand()-0.5)*100;
%             Xc(2, p) = 2*(rand()-0.5)*100;
            Xc(3, p) = zc;
        end        
        t = mean(Xc,2);
        % 探头坐标系的3D坐标
        XXw= R\(Xc-repmat(t,1,npt)); 

%         XXw = [-2,-10, 0; 2, -10, 0; 0, -2, -2; 0, 2, -2;-2, 7, 0;2,7, 0;0, 10, 0]*10;
%         tz = xrand(1,1,[dis-125 dis+125]);
%         tx = xrand(1,1,[-10 10]);
%         ty = xrand(1,1,[-10 10]);
%         t = [tx;ty;tz];
%         npt = size(XXw,1);
%         Xc = [R,t;[0 0 0 1]] * [XXw';ones(1,npt)];
%         Xc = Xc(1:3,:);
        % projection
        xx = [Xc(1,:)./Xc(3,:); Xc(2,:)./Xc(3,:)]*F;
        xx(1,:) = xx(1,:) + K(1,3);
        xx(2,:) = xx(2,:) + K(2,3);
        xxn = xx+randn(2,npt)*nl;
%         xxn = xx+xrand(2,npt,[-1 1])*nl;
        % 测量相机的2d图像坐标
        xxn_norm = [xxn(1,:)-K(1,3); xxn(2,:)-K(2,3)]/F;
% XXw = XXw';
% XXC_norm = K\[xxn;ones(1,npt)];
%         for flag_norm = 1: npt
%             XXC_norm(:,flag_norm) = XXC_norm(:,flag_norm)/norm(XXC_norm(:,flag_norm));
%         end
%         T = opengv('upnp',[1:1:npt],XXw,XXC_norm,[R, t]);
%                         R1 = T(:,1:3)';
%                         t1 = -R1 * T(:,4);
        [R0,t0]= SRPnP1(XXw,xxn_norm);  % 探头到测量相机的转换
%           [R0,t0]= EOPnP(XXw,xxn_norm);  % 探头到测量相机的转换
        t1_3 = [];
        for t1_size = 1:size(t0,2)
            t1_3(:,:,t1_size) = t0(:,t1_size);
        end

        [R1, t1] = bundleAdjustment(XXw', xxn', K, R0, t0);

        % [R1,t1] = select_optimal(XXw,xxn, R0,t1_3, K); % 重投影误差筛选解

        % softPosit优化
%         KICKOUT.numMatchable = 1;
%         KICKOUT.rthldfbeta = zeros(1,200);
% %                 [Rref_t1,tref_t1] = CalPose_PnP_ls(XXw', xxn_t1, K,Rref_t1,tref_t1);
%         [R1, t1] = softPosit(xxn', zeros(size(XXw,2),size(XXw,2)), XXw', zeros(size(XXw,2),size(XXw,2)), 0.1, 0, R1, t1, int32(K(1,1)), 1, KICKOUT, [int32(K(1,3)), int32(K(2,3))]');

        % 这里是用真值筛解
%         Rs = R0;
%         Ts = t1_3;
%         n=size(Rs,3);
%         R1 = Rs(:,:,1);
%         t1 = Ts(:,:,1);
%         %  choose the solution with smallest error
%         error = inf;
%         for i_flag = 1:n
%             rms_all = cal_pose_err([Rs(:,:,i_flag),Ts(:,:,i_flag)],[R, t]);
%             rms1 = rms_all(3);
%             if rms1 < error
%                 error = rms1;
%                 R1 = Rs(:,:,i_flag);
%                 t1 = Ts(:,i_flag);
%             end
%         end

%% 圆特征
        G_scan2mea = [R,t];
        for num_circle = 1:npt
            Xw = XXw(:,num_circle);
            % 空间圆位姿：
            % 单位法向量：n = [nx, ny, nz]
            % 目标圆心在世界坐标系下的三维坐标：O = [Ox, Oy, Oz]
            % 圆法向通过两个角度表示：phi(Z轴，偏航角)、theta(Z轴，滚转角)
            % 圆坐标系在世界坐标系的表示：Rw = Rz*Rx
            phi = xrand(1,1,[-pi, pi]);
            theta = xrand(1,1,[-pi, pi]);
            Rw = [cos(phi), -sin(phi)*cos(theta), sin(phi)*sin(theta);
                sin(phi), cos(phi)*cos(theta), -cos(phi)*sin(theta);
                0, sin(theta), cos(theta)];
            % 圆法向在世界坐标系下可以表示为：
            % nw = Rw*[0 0 1]' 
            %    = [sin(phi)*sin(theta), -cos(phi)*sin(theta), cos(theta)]'
            %    = [nx, ny, nz]'
            nw(:,:,num_circle) = Rw*[0 0 1]';  % 圆法向在世界坐标系下的坐标
            % Xw = xrand(3,1,[-125, 125]);  % 圆心在世界坐标系的三维坐标
            r0 = 3;  % 圆半径mm
            % 圆坐标系到世界坐标系
            G_circle2scan = [Rw, Xw;[0 0 0 1]];
            
            % 轮廓上的点坐标
            npt_circle = 12;  % 一个标志圆轮廓上的点数
            rad_circle = xrand(npt_circle,1,[0, 2*pi]);
            P_ciecle = zeros(3, npt_circle);  % 圆坐标系上
            for ind_npt_circle = 1:npt_circle
                P_ciecle(1, ind_npt_circle) = r0 * cos(rad_circle(ind_npt_circle));
                P_ciecle(2, ind_npt_circle) = r0 * sin(rad_circle(ind_npt_circle));
            end
            Pw = G_circle2scan * [P_ciecle;ones(1,npt_circle)];  % 轮廓上的点在世界坐标系下的坐标
            Pc = G_scan2mea * Pw;  %   % 轮廓上的点在测量相机坐标系下的坐标
            
            xx_circle = [Pc(1,:)./Pc(3,:); Pc(2,:)./Pc(3,:)]*F;
            xx_circle(1,:) = xx_circle(1,:) + K(1,3);
            xx_circle(2,:) = xx_circle(2,:) + K(2,3);
            xxn_circle(:,:,num_circle) = xx_circle+randn(2,npt_circle)*nl;

%             xxn_circle_norm = [xxn_circle(1,:,num_circle)-K(1,3); xxn_circle(2,:,num_circle)-K(2,3)]/F;
%             XXC_circle_norm = K\[xxn_circle(:,:,num_circle);ones(1,npt_circle)];
%             for flag_norm = 1: npt_circle
%                 XXC_circle_norm(:,flag_norm) = XXC_circle_norm(:,flag_norm)/norm(XXC_circle_norm(:,flag_norm));
%             end 
        end
        r0_n = r0;

        
%         for flag = 1:size(R0,3)
%             [Rcircle_3(:,:,flag),tcircle_3(:,:,flag)] = CalPose_circle_ls(XXw, xxn_circle, K, nw, R0(:,:,flag),t1_3(:,:,flag), r0_n);
%         end
%         
%         [R1_circle,t1_circle] = select_optimal(XXw,xxn, Rcircle_3,tcircle_3, K); % 重投影误差筛选解

        % 这里是用真值筛解
%         Rs = Rcircle_3;
%         Ts = tcircle_3;
%         n=size(Rs,3);
%         R1_circle = Rs(:,:,1);
%         t1_circle = Ts(:,:,1);
%         %  choose the solution with smallest error
%         error = inf;
%         for i_flag = 1:n
%             rms_all = cal_pose_err([Rs(:,:,i_flag),Ts(:,:,i_flag)],[R, t]);
%             rms1 = rms_all(3);
%             if rms1 < error
%                 error = rms1;
%                 R1_circle = Rs(:,:,i_flag);
%                 t1_circle = Ts(:,i_flag);
%             end
%         end


        [R1_circle,t1_circle] = CalPose_circle_ls(XXw, xxn_circle, K, nw, R1,t1, r0_n);
%                     [U,~,V] = svd(R1_circle);
%             R1_circle = U*V';  % b2w

        % 选择误差最小的作为估计的位姿结果
        tempy1 = cal_pose_err([R1, t1],[R, t]);
        tempy2 = cal_pose_err([R1_circle,t1_circle],[R, t]);
%         err1 = reprojection_error(XXw,xxn,R1,t1,K);
%         err2 = reprojection_error(XXw,xxn,R1_circle,t1_circle,K);
        if(tempy1(3)>=tempy2(3))
%         if(err1>=err2)
            R1_best = R1_circle;
            t1_best = t1_circle;
        else
            R1_best = R1;
            t1_best = t1;
        end
        
   
%%
%         [R1,t1] = CalPose_PnP_ls(XXw, xxn, K,R1,t1);
        G_scan2mea_t1 = [R1,t1;0 0 0 1];
        G_scan2mea_t1_real = [R,t;0 0 0 1];

        G_scan2ref_t1_test = G_ele2ref_t1 * G_mea2ele_t0 * G_scan2mea_t1;
        G_scan2ref_t1_real = G_ref2p_t0 \ G_e2p_t0 / G_delta_ele * G_mea2ele_t0 * G_scan2mea_t1_real;
        tempy = cal_pose_err(G_scan2ref_t1_test(1:3,:),G_scan2ref_t1_real(1:3,:));
        y = tempy;
        method_list(1).r(j)= y(1);
%         method_list(1).t(j)= y(2);  % 相对误差%
        method_list(1).t(j)= y(3)*1000;  % 绝对误差um
        G_sacn2ref_test_BA(:,:,j) = G_scan2ref_t1_test*G_pt2scan;
        G_sacn2ref_real_BA(:,:,j) = G_scan2ref_t1_real*G_pt2scan;

        G_scan2mea_t1 = [R1_best,t1_best;0 0 0 1];
        G_scan2mea_t1_real = [R,t;0 0 0 1];      

        G_scan2ref_t1_test = G_ele2ref_t1 * G_mea2ele_t0 * G_scan2mea_t1;
        G_scan2ref_t1_real = G_ref2p_t0 \ G_e2p_t0 / G_delta_ele * G_mea2ele_t0 * G_scan2mea_t1_real;
        tempy = cal_pose_err(G_scan2ref_t1_test(1:3,:),G_scan2ref_t1_real(1:3,:));
        y = tempy;

        method_list(2).r(j)= y(1);
%         method_list(1).t(j)= y(2);  % 相对误差%
        method_list(2).t(j)= y(3)*1000;  % 绝对误差um
        
        G_sacn2ref_test(:,:,j) = G_scan2ref_t1_test*G_pt2scan;
        G_sacn2ref_real(:,:,j) = G_scan2ref_t1_real*G_pt2scan;
        showpercent(j,num);          
        
        degree =  180 / pi;
        [Ax_R1, Ay_R1, Az_R1] = dcm2angle(G_scan2ref_t1_test(1:3,1:3),"XYZ");
        [Ax1, Ay1, Az1] = dcm2angle(G_scan2ref_t1_real(1:3,1:3),"XYZ");
        y1 = abs([Ax1;Ay1;Az1] - [Ax_R1; Ay_R1; Az_R1]);
        y2 = abs(G_scan2ref_t1_real(1:3,4) - G_scan2ref_t1_test(1:3,4));
  
        method_list(1).delta_AX(:,j) = y1(1)*degree;    %单位 °
        method_list(1).delta_AY(:,j) = y1(2)*degree;    %单位 °
        method_list(1).delta_AZ(:,j) = y1(3)*degree;    %单位 °
        
        method_list(1).delta_X(:,j) = y2(1) * 1000;           %单位 微米
        method_list(1).delta_Y(:,j) = y2(2) * 1000;           %单位 微米
        method_list(1).delta_Z(:,j) = y2(3) * 1000;           %单位 微米
            %% 绘制坐标系
%             figure;
%             XX_refCam = G_sacn2ref_t1_test*[XXw;ones(1,size(XXw,2))];
% plot3(XX_refCam(1,:), XX_refCam(2,:), XX_refCam(3,:), 'ro', 'MarkerSize', 10, 'LineWidth', 2);hold on;
% % 绘制立方体的局部坐标系
% axis_length = 1000; % 坐标轴长度
% % origin = position; % 坐标系原点为立方体的位置
% G = [eye(3),zeros(3,1); 0 0 0 1];
% origin = G(1:3,4)'; % 坐标系原点
% Rotation = G(1:3,1:3);
% x_axis = origin + (Rotation * [axis_length; 0; 0])';
% y_axis = origin + (Rotation * [0; axis_length; 0])';
% z_axis = origin + (Rotation * [0; 0; axis_length])';
% % 绘制 X 轴
% plot3([origin(1), x_axis(1)], [origin(2), x_axis(2)], [origin(3), x_axis(3)], 'r', 'LineWidth', 2);
% % 绘制 Y 轴
% plot3([origin(1), y_axis(1)], [origin(2), y_axis(2)], [origin(3), y_axis(3)], 'g', 'LineWidth', 2);
% % 绘制 Z 轴
% plot3([origin(1), z_axis(1)], [origin(2), z_axis(2)], [origin(3), z_axis(3)], 'b', 'LineWidth', 2);
% 
% G = G_sacn2ref_t1_test;
% origin = G(1:3,4)'; % 坐标系原点
% Rotation = G(1:3,1:3);
% % origin = t';
% % Rotation = R;
% x_axis = origin + (Rotation * [axis_length; 0; 0])';
% y_axis = origin + (Rotation * [0; axis_length; 0])';
% z_axis = origin + (Rotation * [0; 0; axis_length])';
% % 绘制 X 轴
% plot3([origin(1), x_axis(1)], [origin(2), x_axis(2)], [origin(3), x_axis(3)], 'r', 'LineWidth', 2);
% % 绘制 Y 轴
% plot3([origin(1), y_axis(1)], [origin(2), y_axis(2)], [origin(3), y_axis(3)], 'g', 'LineWidth', 3);
% % 绘制 Z 轴
% plot3([origin(1), z_axis(1)], [origin(2), z_axis(2)], [origin(3), z_axis(3)], 'b', 'LineWidth', 2);
% 
% % 设置图形属性
% xlabel('X');
% ylabel('Y');
% zlabel('Z');
% grid on;
% axis equal;
% title('三维坐标系下的立方体和圆点');
% view(3); % 3D 视图
% % 显示图形
% hold off;

    end
    for k = 1:num-1
        err_t(i,k) = (norm(G_sacn2ref_test(:,4,k) - G_sacn2ref_test(:,4,k+1))-norm(G_sacn2ref_real(:,4,k) - G_sacn2ref_real(:,4,k+1)))*1000;
%         norm(G_sacn2ref_real(:,4,j) - G_sacn2ref_real(:,4,j+1))
        err_t2(i,k) = (norm(G_sacn2ref_test_BA(:,4,k) - G_sacn2ref_test_BA(:,4,k+1))-norm(G_sacn2ref_real_BA(:,4,k) - G_sacn2ref_real_BA(:,4,k+1)))*1000;

    end
    fprintf('\n');
    close all;
    
    % save result
    for k= 1:length(method_list)
        method_list(k).r(index_fail) = [];
        method_list(k).t(index_fail) = [];

        method_list(k).mean_r(i)= mean(method_list(k).r);
        method_list(k).mean_t(i)= mean(method_list(k).t);
        method_list(k).med_r(i)= median(method_list(k).r);
        method_list(k).med_t(i)= median(method_list(k).t);
        method_list(k).std_r(i)= std(method_list(k).r);
        method_list(k).std_t(i)= std(method_list(k).t);

         method_list(k).RMS_AX(i)= rms(method_list(k).delta_AX,2);
        method_list(k).RMS_AY(i)= rms(method_list(k).delta_AY,2);
        method_list(k).RMS_AZ(:,i)= rms(method_list(k).delta_AZ,2);
        
        method_list(k).RMS_X(i)= rms(method_list(k).delta_X,2);
        method_list(k).RMS_Y(i)= rms(method_list(k).delta_Y,2);
        method_list(k).RMS_Z(i)= rms(method_list(k).delta_Z,2);
        
        method_list(k).mean_AX(i)= abs(mean(method_list(k).delta_AX));
        method_list(k).mean_AY(i)= abs(mean(method_list(k).delta_AY));
        method_list(k).mean_AZ(i)= abs(mean(method_list(k).delta_AZ));
        
        method_list(k).mean_X(i)= abs(mean(method_list(k).delta_X));
        method_list(k).mean_Y(i)= abs(mean(method_list(k).delta_Y));
        method_list(k).mean_Z(i)= abs(mean(method_list(k).delta_Z));
    end
end
error = mean(abs(err_t),2);
error_BA = mean(abs(err_t2),2);

%%
yrange= [1 2];
i= 0; w= 1200; h= 600;
figure('position',[100,100,w, h])
% i= 0; w= 400; h= 300;
% yrange= [0 60];
% figure('color','w','position',[w*i,400,w,h]);i=i+1;
subplot(2,3,1)
xdrawgraph(nls,yrange,method_list,'RMS_AX','Pitch RMS Error',...
    'Gaussian Image Noise (pixels)','Pitch RMS Error (degrees)');grid on;axis auto
% saveas(gca,'7.fig');

% yrange= [0 60];
% figure('color','w','position',[w*i,400,w,h]);i=i+1;
subplot(2,3,2)
xdrawgraph(nls,yrange,method_list,'RMS_AY','Yaw RMS Error',...
    'Gaussian Image Noise (pixels)','Yaw RMS Error (degrees)');grid on;axis auto
% saveas(gca,'8.fig');[p

% yrange= [0 200];
% figure('color','w','position',[w*i,400,w,h]);i=i+1;
subplot(2,3,3)
xdrawgraph(nls,yrange,method_list,'RMS_AZ','Roll RMS Error',...
     'Gaussian Image Noise (pixels)','Roll RMS Error (degrees)');grid on;axis auto
% saveas(gca,'9.fig');

% i = 0;
% yrange= [0 8];
% figure('color','w','position',[w*i,500,w,h]);i=i+1;
subplot(2,3,4)
xdrawgraph(nls,yrange,method_list,'RMS_X','\DeltaX RMS Error',...
     'Gaussian Image Noise (pixels)','X RMS Error (um)');grid on;axis auto
% saveas(gca,'10.fig');

% yrange= [0 8];
% figure('color','w','position',[w*i,500,w,h]);i=i+1;
subplot(2,3,5)
xdrawgraph(nls,yrange,method_list,'RMS_Y','\DeltaY RMS Error',...
     'Gaussian Image Noise (pixels)','Y RMS Error (um)');grid on;axis auto
% saveas(gca,'11.fig');

% yrange= [0 20];
% figure('color','w','position',[w*i,500,w,h]);i=i+1;
subplot(2,3,6)
xdrawgraph(nls,yrange,method_list,'RMS_Z','\DeltaZ RMS Error',...
     'Gaussian Image Noise (pixels)','Z RMS Error (um)');grid on;axis auto


%% 绘制折线图
yrange= [0 2];

i= 0; w= 800; h= 600;
figure('position',[100,100,w, h])
subplot(2,2,1)
xdrawgraph2(nls,yrange,method_list,'mean_r','Mean Rotation Error',...
    'Gaussian Image Noise (pixels)','Rotation Error (degrees)',2);grid on;axis auto
subplot(2,2,2)
xdrawgraph2(nls,yrange,method_list,'med_r','Median Rotation Error',...
    'Gaussian Image Noise (pixels)','Rotation Error (degrees)',2);grid on;axis auto
subplot(2,2,3)
xdrawgraph2(nls,yrange,method_list,'mean_t','Mean Translation Error',...
    'Gaussian Image Noise (pixels)','Translation Error (um)',2);grid on;axis auto
subplot(2,2,4)
xdrawgraph2(nls,yrange,method_list,'med_t','Median Translation Error',...
    'Gaussian Image Noise (pixels)','Translation Error (um)',2);grid on;axis auto

% saveas(figure(1),['D:\orbbec\handheldScanner\simulation\matlabCode\experience\result250107\','噪声',num2str(dis/1000),'m.png']); 
% saveas(figure(1),['D:\orbbec\handheldScanner\simulation\matlabCode\experience\result250107\','噪声',num2str(dis/1000),'m.fig']); 


function R = angle2dcm(angle1, angle2, angle3, sequence)
% angle2dcm: 将欧拉角转换为旋转矩阵（方向余弦矩阵 DCM）。
%
% 本函数是 Aerospace Toolbox 中 angle2dcm 的一个通用替代品，
% 它内部调用了 Robotics/Navigation Toolbox 中的 eul2rotm 函数。
%
% 输入:
%   angle1, angle2, angle3 - 对应于旋转序列的三个欧拉角（单位：弧度）。
%   sequence             - 旋转序列字符串，例如 'XYZ', 'ZYX', 'ZYZ' 等。
%
% 输出:
%   R                    - 3x3 的旋转矩阵。

    % eul2rotm 函数期望一个包含三个角度的向量
    angles = [angle1, angle2, angle3];
    
    % 调用 eul2rotm, 注意它使用 'ZYX' 而不是 'zyx'，所以统一大写
    R = eul2rotm(angles, upper(sequence));
end