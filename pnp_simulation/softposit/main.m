close all;
clear;
clc;

addpath softposit;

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


% softPosit(IMAGEPTS, IMAGEADJ, WORLDPTS, WORLDADJ, BETA0, NOISESTD, ...
%     INITROT, INITTRANS, FOCALLENGTH, DISPLEVEL, KICKOUT)


center = [0, 0];
[rot, trans] = softPosit_s(IMAGEPTS, WORLDPTS, INITROT, INITTRANS, ...
    FOCALLENGTH, center);