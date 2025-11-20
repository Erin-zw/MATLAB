function [Rc,tc]=RDLT1(Xw,xxn)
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

x1=[x1;ones(1,length(x1))];
x2=[x2;ones(1,length(x2))];

nc=cross(x1,x2);    Lw=W2-W1;   mw=cross(W1,W2);

%点和点之间的关系;
ui=xxn(1,:).';   vi=xxn(2,:).';
Xi=Xw(1,:).';   Yi=Xw(2,:).';   Zi=Xw(3,:).';
A=zeros(2*n,12);
A(1:2:end,:)=[Xi,zeros(n,1),-Xi.*ui,Yi,zeros(n,1),-Yi.*ui,Zi,zeros(n,1),-Zi.*ui,ones(n,1),zeros(n,1),-ui];
A(2:2:end,:)=[zeros(n,1),Xi,-Xi.*vi,zeros(n,1),Yi,-Yi.*vi,zeros(n,1),Zi,-Zi.*vi,zeros(n,1),ones(n,1),-vi];

%直线和点之间关系;
m=length(W1);
nx=[nc(1,:),nc(1,:)].'; ny=[nc(2,:),nc(2,:)].'; nz=[nc(3,:),nc(3,:)].';
Pt=[W1,W2];
Xi=Pt(1,:).';   Yi=Pt(2,:).';   Zi=Pt(3,:).';
B=[Xi.*nx,Xi.*ny,Xi.*nz,Yi.*nx,Yi.*ny,Yi.*nz,Zi.*nx,Zi.*ny,Zi.*nz,nx,ny,nz];

mx=mw(1,:).';   my=mw(2,:).';   mz=mw(3,:).';
lx=Lw(1,:).';   ly=Lw(2,:).';   lz=Lw(3,:).';
nx=nc(1,:).';   ny=nc(2,:).';   nz=nc(3,:).';
C=zeros(2*m,18);
C(1:2:end,:)=[mx.*nz,zeros(m,1),-mx.*nx,my.*nz,zeros(m,1),-my.*nx,mz.*nz,zeros(m,1),-mz.*nx,lx.*nz,zeros(m,1),-lx.*nx,ly.*nz,zeros(m,1),-ly.*nx,lz.*nz,zeros(m,1),-lz.*nx];
C(2:2:end,:)=[zeros(m,1),mx.*nz,-mx.*ny,zeros(m,1),my.*nz,-my.*ny,zeros(m,1),mz.*nz,-mz.*ny,zeros(m,1),lx.*nz,-lx.*ny,zeros(m,1),ly.*nz,-ly.*ny,zeros(m,1),lz.*nz,-lz.*ny];    
M = [ A(:,1:9), zeros(2*n, 9),A(:,10:12);
      B(:,1:9), zeros(2*m, 9),B(:,10:12);
	  C,zeros(2*m, 3)];
w=-M(:,1:end-1)\M(:,end);
H=reshape(w(1:9),3,3);
[Rr,~] = calcampose(H*Xw,Xw);
D=zeros(2*n,3);
E=zeros(2*n,1);
D(1:2:end,:)=[ones(n,1),zeros(n,1),-xxn(1,:).'];
D(2:2:end,:)=[zeros(n,1),ones(n,1),-xxn(2,:).'];
E(1:2:end,:)=(Rr(3,:)*Xw.*xxn(1,:)-Rr(1,:)*Xw).';
E(2:2:end,:)=(Rr(3,:)*Xw.*xxn(2,:)-Rr(2,:)*Xw).';

Rc=Rr;
tc=((D.'*D)\D.')*E;
end

function [R2,t2] = calcampose(XXc,XXw)

n= length(XXc);

X= XXw;
Y= XXc;

K= eye(n)-ones(n,n)/n;

ux= mean(X,2);
uy= mean(Y,2);
sigmx2= mean(sum((X*K).^2));

SXY= Y*K*(X')/n;
[U, D, V]= svd(SXY);
S= eye(3);
if det(SXY) < 0
    S(3,3)= -1;
end

R2= U*S*(V');
c2= trace(D*S)/sigmx2;
t2= uy-c2*R2*ux;

X= R2(:,1);
Y= R2(:,2);
Z= R2(:,3);
if norm(xcross(X,Y)-Z) > 2e-2
    R2(:,3)= -Z;
end

end