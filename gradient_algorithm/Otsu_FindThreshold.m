%%%%%%%灰度图像二值分割门限
%I为输入灰度图像
function T=Otsu_FindThreshold(I,L_start)
    if isempty(find(I>1))
        Display('Please input image with integer type!');
        T=0;
        return;
    end
    %统计直方图
    [Pi,Pk]=Histeq_My(I,L_start);
    L=L_start:255;
    %计算全局的灰度平均值
    m_G=sum(L.*Pi);
    k_optimum=0;
    delta_max=0;
    %保存多个最大值
    ks=[];
    for k=L_start:255
        %计算第k平均值
        i=L_start:k;    
        Pi_k=Pi(1,1:k+1-L_start);
        m_k=sum(i.*Pi_k);
        %如果被除数为0或1，其值直接为0。详细请参见公式
        if Pk(k+1-L_start)==0 ||Pk(k+1-L_start)==1
            delta=0;
        else
           delta=(m_G*Pk(k+1-L_start)-m_k)^2/((Pk(k+1-L_start))*(1-Pk(k+1-L_start)));
        end   
        %寻找最大值
        if delta>delta_max
            delta_max=delta;
            k_optimum=k;
            ks=[];            
        elseif delta==delta_max %如果有多个最大值，将其记录
            ks=cat(2,ks,k);
        end
        %求多个最大值下标的平均值
        if ~isempty(ks)
            k_optimum=mean(ks);
        end
    end
   T=k_optimum;
end