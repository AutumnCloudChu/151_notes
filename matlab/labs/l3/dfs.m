clearvars,clc

function [record,x,y,rows,columns]=readfile
    fid=fopen('map.txt','r');
    size=fgetl(fid);
    
    dimensions=sscanf(size,'%d');
    rows=dimensions(1);
    columns=dimensions(2);

    record=zeros(rows,columns);
    
    for j=1:rows
        lines=fgetl(fid);
        for i=1:columns
            if strcmp(lines(i),'X')
                record(j,i)=-1;
            elseif strcmp(lines(i),'.')
                record(j,i)=1;
            elseif strcmp(lines(i),'s')
                record(j,i)=0;
                x=i;y=j;
            else
                record(j,i)=2;
            end
        end
    end
    disp(record)
    fclose(fid);
end

function [record,numbers]=seek(record,x,y,numbers,rows,columns)
    if record(y,x)==-1
        numbers=0;
        return;
    else
        if record(y,x)==2
            numbers=numbers+1;
        end
        record(y,x) = -1;

        new_x = x+1;
        new_y = y;
        if new_x <= columns
            [record,new_numbers]=seek(record,new_x,new_y,0,rows,columns);
            numbers = numbers + new_numbers;
        end

        new_x = x;
        new_y = y-1;
        if new_y >= 1
            [record,new_numbers]=seek(record,new_x,new_y,0,rows,columns);
            numbers = numbers + new_numbers;
        end

        new_x = x;
        new_y = y+1;
        if new_y <= rows
            [record,new_numbers]=seek(record,new_x,new_y,0,rows,columns);
            numbers = numbers + new_numbers;
        end

        new_x = x-1;
        new_y = y;
        if new_x >= 1
            [record,new_numbers]=seek(record,new_x,new_y,0,rows,columns);
            numbers = numbers + new_numbers;
        end
    end
end


[record,x,y,rows,columns]=readfile;
[~,numbers]=seek(record,x,y,0,rows,columns);
disp(numbers)



    