close all;
clear;
clc;

img = imread('C:\\Users\\duoleimu\\Desktop\\666.png'); % 读取图像
% img = rgb2gray(img); % 转换为灰度图（如果是彩色图像）

% 确保输入图像是灰度图
    if size(img, 3) ~= 1
        error('输入图像必须是灰度图');
    end

    % 获取图像的尺寸
    [numRows, numCols] = size(img);
    
    % 初始化半高宽值数组
    FWHM_values = zeros(numRows, 1);

    % 定义高斯函数
    gaussianFunc = @(b, x) b(1) * exp(-((x - b(2)) .^ 2) / (2 * b(3) ^ 2)); % b(1):幅值, b(2):均值, b(3):标准差

    % 对每一行进行拟合
    for row = 1:numRows
        % 当前行的像素值
        yData = double(img(row, :));
        
        % 定义 x 数据
        xData = double(1:numCols);

        % 初始猜测参数 [幅值, 均值, 标准差]
        initialGuess = [max(yData), mean(xData), std(xData)];

        % 执行曲线拟合
        options = optimset('Display', 'off'); % 关闭显示
        beta = lsqcurvefit(gaussianFunc, initialGuess, xData, yData, [], [], options);

        % 从拟合参数中提取标准差
        stdDev = beta(3);

        % 计算半高宽
        FWHM = 4 * stdDev;

        % 存储结果
        FWHM_values(row) = FWHM;
    end

    % 显示或返回结果
    disp(FWHM_values);