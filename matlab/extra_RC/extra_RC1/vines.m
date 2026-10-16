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
clearvars,clc,format long g
str=input('vines:','s');cnt=0;max=0;dig_position=[];dig_class=[];size=0;
for i=1:strlength(str)
    if str(i)=='<'
        cnt=cnt+1;
        if cnt>max
            max=cnt;
        end
    elseif str(i)=='>'
        cnt=cnt-1;
    else
        dig_position=[dig_position,i];
        dig_class=[dig_class,cnt];
    end
end
for i=1:max
    numbers=[];
    class_dig_position=find(dig_class==i);
    class_dig_position=dig_position(class_dig_position);
    if isempty(class_dig_position)
        continue;
    end
    num=str(class_dig_position(1));
    if isscalar(class_dig_position)
        numbers=[str2double(num)];
    end
    for j=2:length(class_dig_position)
        if j==length(class_dig_position)
            num=[num,str(class_dig_position(j))];
            numbers=[numbers,str2double(num)];
        elseif str(class_dig_position(j-1)+1)=='>' || str(class_dig_position(j)-1)=='<'
            numbers=[numbers,str2double(num)];
            num=str(class_dig_position(j));
        else
            num=[num,str(class_dig_position(j))];
        end
    end
    size=size+i*sum(numbers);
end
disp(size)