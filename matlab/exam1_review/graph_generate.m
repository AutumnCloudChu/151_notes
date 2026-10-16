clearvars,clc
n=input('input the numbers of n: ');
xlist=[0,-1+2.*rand([1,n-1])];
ylist=[0,-1+2.*rand([1,n-1])];
axis equal; hold on; cla
xlim([-1,1])
ylim([-1,1])
flag=0; cnt=0;x=0;y=0;visited=[1,zeros(1,n-1)];
scatter(xlist,ylist,100,'yellow','filled')
b=0;    
for i=0:n-2
    idx=calculate(i,x,y,xlist,ylist,visited);
    line([x,xlist(idx)],[y,ylist(idx)],'Color','r')
    pause(0.2)
    x=xlist(idx);y=ylist(idx);
    visited(idx)=1;
end

line([x,0],[y,0],'Color','r')
    
function idx=calculate(cnt,x,y,xlist,ylist,visited)
    dist=(xlist-x).^2+(ylist-y).^2;
    dist(visited==1)=0;
    if mod(cnt,2)==0
        dist(dist==0)=8;
        [~,idx]=min(dist);
    else
        [~,idx]=max(dist);
    end
end




    