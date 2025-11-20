% function y=hx(zita,m)
% for i=-m:1:m
%     for j=-m:1:m
%         h(i+m+1,j+m+1)=-(j)/(zita)^2*1/(2*pi*zita^2)*exp(-((i)^2+(j)^2)/(2*zita^2));
%     end
% end
% y=h;



% function y=hx(zita,m)
% for i=-m:1:m
%     for j=-m:1:m
%         h(i+m+1,j+m+1)=-(j)/(zita)^2*1/(2*pi*zita^2)*exp(-((i)^2+(j)^2)/(2*zita^2));
%     end
% end
% y=h;


function y = hx(zita, m)
    % 预分配矩阵
    [Y, X] = meshgrid(-m:m, -m:m);
    % 定义一个高斯导数滤波器,用于计算图像的梯度
    h = -(Y) / (zita^2) .* (1 / (2 * pi * zita^2)) .* exp(-(X.^2 + Y.^2) / (2 * zita^2));
    y = h;

