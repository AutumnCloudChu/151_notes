clearvars, clc

%%
% part1
str=input('','s');
num_list=[];pos_list=[];numbers=[];
for i=1:strlength(str)
    if str(i)<='9' && str(i)>='0'
        num_list=[num_list,i];
    end
end
for i=1:numel(num_list)
    if ismember(num_list(i)-1,num_list)==false && ismember(num_list(i)+1,num_list)==false
        pos_list=[pos_list,num_list(i),num_list(i)];
    elseif ismember(num_list(i)-1,num_list)==false || ismember(num_list(i)+1,num_list)==false
        pos_list=[pos_list,num_list(i)];
    end
end
for i=1:(numel(pos_list)/2)
    num=str2double(str(pos_list(2*i-1):pos_list(2*i)));
    numbers=[numbers,num];
end
disp(sum(numbers))

%%
% part2
main()

function [cnt,location]=calculate(line,class,location)
    cnt=0; new_list=0;
    while location<=strlength(line) && ~strcmp(line(location),'>')
        if strcmp(line(location),'<')
            location=location+1;
            [new_cnt,new_location]=calculate(line,class+1,location);
            new_list=new_list+new_cnt;
            location=new_location-1;
        else
            cnt=cnt*10+str2double(line(location));
        end
        location=location+1;
    end
    location=location+1;
    cnt=cnt*class;
    cnt=cnt+new_list;
end

function main()
    clearvars,clc,format long g
    fid=fopen("extra-rc-1-inputs.txt",'r');
    fgetl(fid); vines=fgetl(fid);
    % vines=input('input the vines: ','s');
    fclose(fid);
    location=1;sum=0;
    while location<=strlength(vines)
        [cnt,location]=calculate(vines,0,location);
        sum=sum+cnt;
    end
    disp(cnt)
end