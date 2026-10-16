clearvars,clc
fid=fopen('extra-rc-2-inputs.txt','r');
title=fgetl(fid);
line=fgetl(fid);
fclose(fid);
num_list=sscanf(line,'%d');
m=max(num_list); logical_array=zeros(1,m);
for j=1:3:numel(num_list)
    current_line=num_list(j:j+2,1);
    switch current_line(1)
        case 1
            logical_array(current_line(2):current_line(3)-1)=1;
        case 2
            logical_array(current_line(2):current_line(3)-1)=0;
        otherwise
            logical_array(current_line(2):current_line(3)-1)=~logical_array(current_line(2):current_line(3)-1);
    end
end
open_total=numel(find(logical_array==1));
disp(open_total)
% 609127
