% Author :  Ping Wang                                                        
% Contact:  pingwangsky@gmail.com 
% This programe is implemented in matlab 2013a
% License:  Copyright (c) 2019 Ping Wang, All rights reserved                    
% My site:  https://sites.google.com/view/ping-wang-homepage 

function [R,T]=SVDdecomposition(Xc,X)
% This routine solves the exterior orientation problem for a point cloud
% given in both camera and world coordinates. It is described in:
% Umeyama S. Least-Squares Estimation of Transformation Parameters Between 2 Point Patterns. 
% IEEE Transactions on Pattern Analysis & Machine Intelligence, 1991, 13(4):376-380.

%% using SVD's method;
n=length(Xc);
% derive the centroid of the two point-clouds
p1=mean(Xc,2);
p2=mean(X,2);
%compute the matrix H = sum(F'*G^{T})
P1=(Xc-p1*ones(1,n));
P2=(X-p2*ones(1,n));
H=P1*P2';
%decompose this matrix (SVD) to obtain rotation
[U,~,V]=svd(H);
%calculate R and T;
R=U*V';  %or R=(V*U')';
if det(R)<0
    V_prime(:,1)=V(:,1);
    V_prime(:,2)=V(:,2);
    V_prime(:,3)=-V(:,3);
    R=U*V_prime';
end
T=p1-R*p2;

end



