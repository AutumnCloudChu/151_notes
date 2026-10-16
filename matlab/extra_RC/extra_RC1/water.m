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
height_position_cell=cell(1,numel(unique(numbers)));
new_numbers=numbers;left_stone=0;right_stone=0;
for i=1:length(numbers)
    if i==1 
        if numbers(1)>=numbers(2)
            left_stone=1;
            break
        end
    elseif i==length(numbers)
        break
    elseif numbers(i-1)<=numbers(i) && numbers(i+1)<=numbers(i) 
        left_stone=i;
        break
    end
end
for i=1:length(numbers)
    if i==1 
        if numbers(end)>=numbers(end-1)
            right_stone=length(numbers);
            break
        end
    elseif i>length(numbers)-left_stone+1
        break
    elseif i~=length(numbers) && numbers(end-i)<=numbers(end-i+1) && numbers(end-i+2)<=numbers(end-i+1)
        right_stone=length(numbers)-i+1;
        break
    end
end
a=0;b=0;
for i=1:numel(unique(numbers))
    max_position=find(new_numbers==max(new_numbers));
    new_numbers(1,1:left_stone-1)=0;
    new_numbers(1,right_stone+1:end)=0;
    height_position_cell{i}=max_position;
    new_numbers(max_position)=0;
    if left_stone*right_stone~=0 && new_numbers(left_stone)==0 && new_numbers(right_stone)==0
        break
    end
end
height_position_cell{1}=[min(height_position_cell{1}),max(height_position_cell{1})];
maxh=0;minh=numel(numbers);
for i=2:numel(height_position_cell)
    current_list=height_position_cell{i};
    for j=1:numel(current_list)
        if current_list(j)<maxh && current_list(j)>minh
            current_list(j)=0;
        end
    end
    height_position_cell{i}=[min(current_list),max(current_list)];
    if max(current_list)>maxh
        maxh=max(current_list);
    end
    if min(current_list)<minh
        minh=min(current_list);
    end
end
if left_stone*right_stone==0
    V=0;
else
    current_list=height_position_cell{1};
    maxh=current_list(2);minh=current_list(1);
    V=(current_list(2)-current_list(1)-1)*numbers(current_list(1))-sum(numbers(1,current_list(1)+1:current_list(2)-1));
    if V<0
        V=0;
    end
    for i=2:numel(unique(numbers))
        current_list=height_position_cell{i};
        if isempty(current_list)
            continue;
        end
        maximam=current_list(2);minimam=current_list(1);
        if maximam==0
            continue;
        end
        height=numbers(maximam);
        if maximam<minh
            add=height*(minh-minimam-1)-sum(numbers(1,minimam+1:minh-1));
            minh=minimam;
        elseif minimam>maxh
            add=height*(maximam-maxh-1)-sum(numbers(1,maxh+1:maximam-1));
            maxh=maximam;
        else
            add=height*(minh-minimam+maximam-maxh-2)-sum(numbers(1,minimam+1:minh-1))-sum(numbers(1,maxh+1:maximam-1));
            maxh=maximam;minh=minimam;
        end
        if add<0
            add=0;
        end
        V=V+add;
    end
end
disp(V)
