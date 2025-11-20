close all;
clear;
clc;

addpath softposit;
addpath epnp;
addpath SRPnP;

IMAGEPTS = [172.3829, -15.4229;
            174.9147, -183.8248;
            -28.3942, -147.8052;
            243.2142, 105.4463;
            252.6934, -72.3310;
            25.7430, -28.9218;
            35.9377, 149.1948];

IMAGEADJ = [1, 1, 0, 1, 0, 0, 0;
            1, 1, 1, 0, 1, 0, 0;
            0, 1, 1, 0, 0, 1, 0;
            1, 0, 0, 1, 1, 0, 1;
            0, 1, 0, 1, 1, 1, 0;
            0, 0, 1, 0, 1, 1, 1;
            0, 0, 0, 1, 0, 1, 1;];

WORLDPTS = [-0.5, -0.5, -0.5;
             0.5, -0.5, -0.5;
             0.5,  0.5, -0.5;
            -0.5,  0.5, -0.5;
            -0.5, -0.5,  0.5;
             0.5, -0.5,  0.5;
             0.5,  0.5,  0.5;
            -0.5,  0.5,  0.5;];

WORLDADJ = [1, 1, 0, 1, 1, 0, 0, 0;
            1, 1, 1, 0, 0, 1, 0, 0;
            0, 1, 1, 1, 1, 0, 1, 0;
            1, 0, 1, 1, 1, 0, 0, 1;
            1, 0, 0, 0, 1, 1, 0, 1;
            0, 1, 0, 0, 1, 1, 1, 0;
            0, 0, 1, 0, 0, 1, 1, 1;
            0, 0, 0, 1, 1, 0, 1, 1;];

BETA0 = 0.0002;
NOISESTD = 0;
INITROT = [0.9149, 0.1910, -0.3558;
          -0.2254, 0.9726, -0.0577;
           0.3350, 0.1330, 0.9328];

INITTRANS = [0; 0; 50];
FOCALLENGTH = 1500;
DISPLEVEL = 5;
KICKOUT.numMatchable = 7;
KICKOUT.rthldfbeta = zeros(1,100);

center = [0, 0];
% [rot, trans] = softPosit_s(IMAGEPTS, WORLDPTS, INITROT, INITTRANS, ...
%     FOCALLENGTH, center);


npt_fixed = 7;

R_gt_current = [0.9848, 0, -0.1736;
    0, 1, 0;
    0.1736, 0, 0.9848];
t_gt_current = [0;
    0;
    30];

XXw_model = [xrand(2,npt_fixed,[-75 75]); zeros(1,npt_fixed)];
f_cam = 7060;
noise_level = 0.5;

Xc = R_gt_current * XXw_model + repmat(t_gt_current,1,npt_fixed);

xx_ideal = [Xc(1,:)./Xc(3,:); Xc(2,:)./Xc(3,:)] * f_cam;
xx_noisy_pixels = xx_ideal + randn(2,npt_fixed) * noise_level;
xx_normalized_noisy = xx_noisy_pixels ./ f_cam;



[INITROT, INITTRANS] = EPnP_GN(XXw_model, ...
    xx_normalized_noisy);


XXw_model = XXw_model' / f_cam;
center = [0, 0];
[rot, trans] = softPosit_s(xx_ideal', XXw_model, INITROT, INITTRANS, ...
    f_cam, center);