function imagedata = processImage(imagePath)
    Xinxi = imfinfo(imagePath); % 获取图像信息
    [image, map] = imread(imagePath);
    
    % 删除小面积的连通区域
    mask = bwareaopen(image, 500, 8);
    image(~mask) = 0;

    % 判断图像类型
    if strcmp('truecolor', Xinxi.ColorType)
        image = im2uint8(rgb2gray(image));
    elseif strcmp('indexed', Xinxi.ColorType)
        image = im2uint8(ind2gray(image, map));
    end

    % 中值滤波
    imagedata = medfilt2(image, [6 3], 'symmetric');
    
    % 初始参数设置
    ori = double(imagedata);
    zita = 5 / sqrt(3);
    h_size = 2 * ceil(3 * zita - 1) + 1;
    h_N1 = (h_size - 1) / 2;
    [height, width] = size(ori);
    image_1 = zeros(height, width);
    yuzhi1 = 50;
    ftt_max2 = -2;
    kk = 1;

    % 高斯导数滤波器计算二阶导数
    hx = hx(zita, h_N1);
    hy = hy(zita, h_N1);
    hxx = hxx(zita, h_N1);
    hxy = hxy(zita, h_N1);
    hyy = hyy(zita, h_N1);

    for i = h_N1 + 1:height - h_N1
        for j = h_N1 + 1:width - h_N1
            if (ori(i, j) > yuzhi1)
                ori_1 = ori(i - h_N1:i + h_N1, j - h_N1:j + h_N1);
                gx = sum(sum(ori_1 .* hx));
                gy = sum(sum(ori_1 .* hy));
                gxx = sum(sum(ori_1 .* hxx));
                gyy = sum(sum(ori_1 .* hyy));
                gxy = sum(sum(ori_1 .* hxy));

                % Hessian矩阵求取
                H = [gxx, gxy; gxy, gyy];
                [V, D] = eig(H);

                if abs(D(1, 1)) >= abs(D(2, 2))
                    nx_ny = V(:, 1);
                    fttmax = D(1, 1);
                else
                    nx_ny = V(:, 2);
                    fttmax = D(2, 2);
                end

                nx = nx_ny(1);
                ny = nx_ny(2);
                if (abs(ny / nx) < 1) && (fttmax < ftt_max2)
                    t = -(nx * gx + ny * gy) / (nx^2 * gxx + 2 * nx * ny * gxy + ny^2 * gyy);
                    if (abs(t * nx) <= 0.5) && (abs(t * ny) <= 0.5)
                        image_1(i, j) = 255;
                        img(i,j,1) = 1;
                        img(i,j,2) = 0;
                        img(i,j,3) = 0;
                        kk = kk + 1;
                    end
                end
            end
        end
    end
end
