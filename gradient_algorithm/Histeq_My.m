%%%直方图计算
%L_start取值为0和1
function [Pi,Pk]=Histeq_My(I,L_start)
    [M,N]=size(I);
    if L_start
        hist_I=zeros(1,255);
        %遍历图像，对每一个灰度分量进行数量统计
        for i=1:M*N
            if I(i)~=0
                hist_I(I(i))=hist_I(I(i))+1;
            end
        end      
        %找出图像中的非零元素的个数
        c=length(find(I>0));
        Pi=hist_I/c;
        Pk=zeros(1,255);
        for k=1:255
            Pi_k=Pi(1:k);
            Pk(k)=sum(Pi_k);
        end            
    else
        hist_I=zeros(1,256);
        %每一个值加1，消除零值，以与矩阵的下标对应
        I=I+1;
        %遍历图像，对每一个灰度分量进行数量统计
        for i=1:M*N
            hist_I(I(i))=hist_I(I(i))+1;
        end
        Pi=hist_I/(M*N);
        Pk=zeros(1,256);
        for k=1:256
            Pi_k=Pi(1:k);
            Pk(k)=sum(Pi_k);
        end
    end
    %显示直方图统计信息
%     for x=L_start:255
%         x_ps=[x,x];
%         y_ps=[Pi(x+1-L_start),0];
%         plot(x_ps,y_ps);
%         hold on
%     end
%     hold off    
end