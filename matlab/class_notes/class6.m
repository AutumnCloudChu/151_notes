clearvars,clc

%%
% exercise1
function add()
    numbers=input('input two numbers: ','s');
    num_list=sscanf(numbers,'%d');
    disp(sum(num_list))
end

add()

%%
% structures
% eg1
car=struct();
car.color='r';
car.size=[1,2];

% eg2
student(1)=struct('name','iris num', 'gender','female',...
'marks',[30 65 42]);
student(2)=struct('name','jessica wen','gender','female',...
'marks',[98 87 73]);
student(3)=struct('name','paul wallace','gender','male',...
'marks',[65 72 68]);

[~,i]=max([student(1:3).marks]);
disp(student(ceil(i/3)).name)