clearvars,clc

function [pos,n,len]=readfile()
    fid=fopen('input_ex5.txt','r');
    line=fgetl(fid);
    fclose(fid);
    pos=sscanf(line,'%d');
    len=pos(1); n=pos(2);
    pos=pos(3:end);
end

function writefile(structure,total)
    fid=fopen('output_ex5.txt','a');
    for k=1:total
        directions={'L',' ','R'};
        fprintf(fid,'%d%c ',ceil(structure(k).pos),directions{structure(k).dir+2});
    end
    fclose(fid);
end


function animate()
    [pos,n,len]=readfile();
    fid=fopen('output_ex5.txt','w');
    fclose(fid);
    dir=randi([0,1],n,1);
    dir(dir==0)=-1;
    color={'r','g','g'};
    pos=pos-0.5;
    v=1;dt=0.02;height=len/2;cntl=0;cntr=0;cnt=0;
    ant(n)=struct('pos',0,'dir',0,'color',0,'height',0);
    arrive=zeros(1,n);
    for i=1:n
        ant(i)=struct('pos',pos(i),'dir',dir(i),'color',color{dir(i)+2},'height',height);
    end
    axis equal, hold on
    while ismember(0,arrive)
        cla
        line([0,len],[height,height],'Color','w')
        line([len/4,len/4],[0,height],'Color','w')
        line([len*0.75,len*0.75],[0,height],'Color','w')
        yline(0,'Color','w')
        for i=1:n
            line([ant(i).pos-0.5,ant(i).pos+0.5],[ant(i).height,ant(i).height],'Color',ant(i).color,'LineWidth',2)
        end

        if mod(cnt,50)==0
            writefile(ant,n)
        end

        for i=1:n
            for j=i+1:n
                if ant(i).dir*ant(j).dir==-1 && abs(ant(i).pos-ant(j).pos)-2*v*dt<=1
                    if ant(i).dir==1 && ant(i).pos<ant(j).pos
                        ant(i).dir=-ant(i).dir; ant(j).dir=-ant(j).dir;
                        ant(i).color=color{ant(i).dir+2}; ant(j).color=color{ant(j).dir+2};
                    end
                    if ant(i).dir==-1 && ant(i).pos>ant(j).pos
                        ant(i).dir=-ant(i).dir; ant(j).dir=-ant(j).dir;
                        ant(i).color=color{ant(i).dir+2}; ant(j).color=color{ant(j).dir+2};
                    end
                end
            end
        end
        for i=1:n
            ant(i).pos=ant(i).pos+ant(i).dir*dt;
        end
        for i=1:n
            if ant(i).pos<=-0.5 && arrive(i)==0
                cntl=cntl+1;
                ant(i).height=0.2*(cntl-1); ant(i).dir=0; ant(i).pos=-0.55;
                arrive(i)=1;
            end
            if ant(i).pos>=len+0.5 && arrive(i)==0
                cntr=cntr+1;
                ant(i).height=0.2*(cntr-1); ant(i).dir=0; ant(i).pos=len+0.55;
                arrive(i)=1;
            end
        end
        pause(dt)
        cnt=cnt+1;
    end
    cla;
    line([0,len],[height,height],'Color','w')
    line([len/4,len/4],[0,height],'Color','w')
    line([len*0.75,len*0.75],[0,height],'Color','w')
    yline(0,'Color','w')
    for i=1:n
        line([ant(i).pos-0.5,ant(i).pos+0.5],[ant(i).height,ant(i).height],'Color',ant(i).color,'LineWidth',2)
    end
    writefile(ant,n)
end

animate()

    

