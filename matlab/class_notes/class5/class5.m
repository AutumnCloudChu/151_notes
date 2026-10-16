clearvars,clc
%%
% file open
% fileid(name in program)=fopen('file.txt', 'permission')
% file.txt is the file's real name and permission has:
% Read only: r ,Write in a new file: w
% Append to a file: a , Read and write: r+
% Read and overwrite: w+ ,Read and append: a+

% write in file
% fprintf(fileid,'string',variables)

% read a file
% fscanf(fileid,'format'), not very useful
% a whole line: fgetl(fileid)

% file close
% ANY OPENED STREAM MUST BE CLOSED
% fclose(fileid)

% example1
fid=fopen('detail.txt','r'); cnt=0; documents={};flag=0;line=' ';
while line ~=-1
    line=fgetl(fid);
    documents{end+1}=line;
    cnt=cnt+1;
end
fclose(fid);
documents(end)=[];
len=length(documents);
rand=randperm(len,len);
id=fopen('new.txt','w');
for i=1:len
    line=documents{rand(i)};
    locations=find(isspace(line)==1);
    firstname=line(1:locations(1)-1);
    name=line(locations(1)+1:locations(2)-1);
    email=line(locations(2):end);
    fprintf(id,'%c',[name,' ',firstname,email]);
    fprintf(id,'\n');
end
fclose(id);
    
