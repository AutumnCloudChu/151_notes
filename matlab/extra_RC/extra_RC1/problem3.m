% part1
clearvars,clc
str=input('input the height of stones:','s');
num='';numbers=[];
for i=1:strlength(str)
    if str(i)==' ' 
        numbers=[numbers,str2double(num)];
        num='';
    elseif i==strlength(str)
        num=[num,str(i)];
        numbers=[numbers,str2double(num)];
    else
        num=[num,str(i)];
    end
end
add=0;summary=0;
for i=1:length(numbers)
    if i==1 || i==length(numbers)
        add=0;
    else
        left_height=numbers(1,1:i-1);
        right_height=numbers(1,i+1:length(numbers));
        if max(right_height)<numbers(i) || max(left_height)<numbers(i)
            add=0;
        else
            add=max(left_height)*max(right_height);
        end
    end
    summary=summary+add;
end
disp(summary)

%%
% part2

main()

function [leftwalls,rightwalls]=find_wall(heights)
    rightwalls=[zeros(1,numel(heights)-1),heights(end)];
    leftwalls=[heights(1),zeros(1,numel(heights)-1)];
    for i=1:numel(heights)-1
        right_list=heights(i+1:end,:);
        rightwall=max(right_list);
        if rightwall<heights(i)
            rightwall=0;
        end
        rightwalls(i)=rightwall;
    end
    for j=numel(heights):-1:2
        left_list=heights(1:j-1,:);
        leftwall=max(left_list);
        if leftwall<heights(j)
            leftwall=0;
        end
        leftwalls(j)=leftwall;
    end
end

function main()
    clearvars,clc
    fid=fopen("extra-rc-1-inputs.txt",'r');
    for i=1:4
        fgetl(fid);
    end
    towers=fgetl(fid);
    fclose(fid);
    cnt=0;
    heights=sscanf(towers,'%d');
    [leftwalls,rightwalls]=find_wall(heights);
    for k=2:numel(heights)-1
        wall=min(leftwalls(k),rightwalls(k));
        if wall~=0
            current=wall-heights(k);
        else
            continue
        end
        cnt=cnt+current;
    end
    disp(cnt)
end
