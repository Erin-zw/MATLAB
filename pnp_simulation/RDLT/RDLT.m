% Author :  Ping Wang                                                        
% Contact:  pingwangsky@gmail.com 
% This programe is implemented in matlab 2013a
% License:  Copyright (c) 2019 Ping Wang, All rights reserved                    
% My site:  https://sites.google.com/view/ping-wang-homepage 

function [Rc,tc]=RDLT(Xw,xxn)
n=length(Xw);
%% Input checks
if (n < 4)
	error('At least  4  points are supplied.');
end

if(n<=15)
    index=nchoosek(1:n,2)';
    W1=Xw(:,index(1,:));
    W2=Xw(:,index(2,:));
    x1=xxn(:,index(1,:));
    x2=xxn(:,index(2,:));
end

if (n>15)
    index1=randperm(n);
    index2=randperm(n);
    W1=[Xw(:,1:end),Xw(:,index1)];
    W2=[Xw(:,[2:end,1]),Xw(:,index2)];
    x1=[xxn(:,1:end),xxn(:,index1)];
    x2=[xxn(:,[2:end,1]),xxn(:,index2)];
end

x1=[x1;ones(1,length(x1))]; x2=[x2;ones(1,length(x2))];
nc=cross(x1,x2);    Lw=W2-W1;   mw=cross(W1,W2);

% representating the transformation vector t;
u=xxn(1,:); v=xxn(2,:);

u_mean=sum(u)/n;    v_mean=sum(v)/n;
P_mean=sum(Xw,2)./n;    Pu_mean=sum(Xw.*[u;u;u],2)./n;
Pv_mean=sum(Xw.*[v;v;v],2)./n;

P_tilde=Xw-P_mean*ones(1,n);
Pu_tilde=Xw.*[u;u;u]-Pu_mean*ones(1,n);
Pv_tilde=Xw.*[v;v;v]-Pv_mean*ones(1,n);
u_tilde=u-u_mean*ones(1,n); v_tilde=v-v_mean*ones(1,n);

% getting equations from points;
Px=P_tilde(1,:).';  Py=P_tilde(2,:).';  Pz=P_tilde(3,:).';
Ux=Pu_tilde(1,:).'; Uy=Pu_tilde(2,:).'; Uz=Pu_tilde(3,:).';
Vx=Pv_tilde(1,:).'; Vy=Pv_tilde(2,:).'; Vz=Pv_tilde(3,:).';
A=zeros(2*n,10);
A(1:2:end,:)=[-Px,zeros(n,1),Ux,-Py,zeros(n,1),Uy,-Pz,zeros(n,1),Uz,u_tilde.'];
A(2:2:end,:)=[zeros(n,1),-Px,Vx,zeros(n,1),-Py,Vy,zeros(n,1),-Pz,Vz,v_tilde.'];

% getting equations from lines;
m=length(W1);
nx=[nc(1,:),nc(1,:)].'; ny=[nc(2,:),nc(2,:)].'; nz=[nc(3,:),nc(3,:)].';
Pt=[W1,W2];
PP=Pt-P_mean*ones(1,length(Pt));
PPx=PP(1,:).';  PPy=PP(2,:).';  PPz=PP(3,:).';
Ux=Pu_mean(1);  Uy=Pu_mean(2);  Uz=Pu_mean(3);
Vx=Pv_mean(1);  Vy=Pv_mean(2);  Vz=Pv_mean(3);
Xi=Pt(1,:).';   Yi=Pt(2,:).';   Zi=Pt(3,:).';
B=[PPx.*nx,PPx.*ny,Ux*nx+Vx*ny+Xi.*nz,PPy.*nx,PPy.*ny,Uy*nx+Vy*ny+Yi.*nz,PPz.*nx,PPz.*ny,Uz*nx+Vz*ny+Zi.*nz,u_mean*nx+v_mean*ny+nz];

mx=mw(1,:).';   my=mw(2,:).';   mz=mw(3,:).';
lx=Lw(1,:).';   ly=Lw(2,:).';   lz=Lw(3,:).';
nx=nc(1,:).';   ny=nc(2,:).';   nz=nc(3,:).';
C=zeros(2*m,19);
C(1:2:end,:)=[mx.*nz,zeros(m,1),-mx.*nx,my.*nz,zeros(m,1),-my.*nx,mz.*nz,zeros(m,1),-mz.*nx,lx.*nz,zeros(m,1),-lx.*nx,ly.*nz,zeros(m,1),-ly.*nx,lz.*nz,zeros(m,1),-lz.*nx,zeros(m,1)];
C(2:2:end,:)=[zeros(m,1),mx.*nz,-mx.*ny,zeros(m,1),my.*nz,-my.*ny,zeros(m,1),mz.*nz,-mz.*ny,zeros(m,1),lx.*nz,-lx.*ny,zeros(m,1),ly.*nz,-ly.*ny,zeros(m,1),lz.*nz,-lz.*ny,zeros(m,1)];

M=[A(:,1:end-1),zeros(2*n,9),A(:,end);
   B(:,1:end-1),zeros(2*m,9),B(:,end);
   C];

% estimate w using the linear method;
w=-M(:,1:end-1)\M(:,end);

H=reshape(w(1:9),3,3);

[Rr,~] = SVDdecomposition(H*Xw,Xw);

D=zeros(2*n,3); E=zeros(2*n,1);
D(1:2:end,:)=[ones(n,1),zeros(n,1),-xxn(1,:).'];
D(2:2:end,:)=[zeros(n,1),ones(n,1),-xxn(2,:).'];
E(1:2:end,:)=(Rr(3,:)*Xw.*xxn(1,:)-Rr(1,:)*Xw).';
E(2:2:end,:)=(Rr(3,:)*Xw.*xxn(2,:)-Rr(2,:)*Xw).';

Rc=Rr;
tc=((D.'*D)\D.')*E;

end
