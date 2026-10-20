main()

function outcome=dist(pos1,pos2)
    outcome=sqrt(sum((pos1-pos2).^2,2));
end

function stars=newton(stars,dt)
    for j=1:3
        list=[1,2,3];list(j)=[];
        idx1=list(1);idx2=list(2);
        oldv=[stars(j).v];
        v=oldv;
        dist1=dist(stars(idx1).pos,stars(j).pos);
        dist2=dist(stars(idx2).pos,stars(j).pos);
        v(1)=v(1)-4*pi^2*stars(idx1).m*stars(j).m*(stars(j).pos(1)-stars(idx1).pos(1))/(dist1^3);
        v(1)=v(1)-4*pi^2*stars(idx2).m*stars(j).m*(stars(j).pos(1)-stars(idx2).pos(1))/(dist2^3);
        v(2)=v(2)-4*pi^2*stars(idx1).m*stars(j).m*(stars(j).pos(2)-stars(idx1).pos(2))/(dist1^3);
        v(2)=v(2)-4*pi^2*stars(idx2).m*stars(j).m*(stars(j).pos(2)-stars(idx2).pos(2))/(dist2^3);
        stars(j).v=v;
    end
    for j=1:3
        pos=[stars(j).pos];
        v=[stars(j).v];
        pos=pos+v*dt;
        stars(j).pos=pos;
    end
end

function str=num_only(str)
    for i=1:strlength(str)
        old=str(i);
        if ~(old<='9' && old>='0'|| old=='.' || old=='-')
            str=replace(str,old,' ');
        end
    end
end

function [t,dt,stars]=readfile()
    fid=fopen("extra-rc-2-inputs.txt",'r');
    for k=1:95
        fgetl(fid);
    end
    line=fgetl(fid);
    line=num_only(line);
    dt=sscanf(line,'%f');
    line=fgetl(fid);
    line=num_only(line);
    t=sscanf(line,'%d');
    stars(3)=struct('pos',0,'v',0,'m',0,'r',0);
    for i=1:3
        line=fgetl(fid);
        line=num_only(line);
        list=sscanf(line,'%f');
        stars(i)=struct('pos',[list(2),list(3)],'v',[list(4),list(5)],'m',list(6),'r',list(7));
    end
    fclose(fid);
end

function main()
    clearvars,clc,cla
    [t,dt,stars]=readfile();
    axis equal, hold on
    for i=1:floor(t/dt)
        color={'r','g','b'};
        range=max(abs([[stars(1).pos],[stars(2).pos],[stars(3).pos]]));
        xlim(1.5.*[-range,range])
        ylim(1.5.*[-range,range])
        for j=1:3
            rectangle('Position',[stars(j).pos(1)-stars(j).r,stars(j).pos(2)-stars(j).r,2*stars(j).r,2*stars(j).r],'Curvature',[1,1],'EdgeColor',color{j},'FaceColor',color{j});
        end
        pause(dt)
        stars=newton(stars,dt);
    end
end



        




