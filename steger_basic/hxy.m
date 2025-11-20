% function y=hxy(zita,m)
% for i=-m:1:m
%     for j=-m:1:m
%         h(i+m+1,j+m+1)=((i)*(j)/(zita)^4)*(1/(2*pi*(zita)^2))*exp(-((i)^2+(j)^2)/(2*zita^2));
%     end
% end
% y=h;


function y = hxy(zita, m)
    % 使用 meshgrid 生成坐标矩阵
    [Y, X] = meshgrid(-m:m, -m:m);
    
    % 计算 h 矩阵，避免循环
    h = (X .* Y / (zita^4)) .* (1 / (2 * pi * zita^2)) .* exp(-(X.^2 + Y.^2) / (2 * zita^2));
    
    y = h;
