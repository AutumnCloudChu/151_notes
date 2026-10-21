part1()
part2()

function [budget,terrain,pattern]=readfile()
    fid=fopen("extra-rc-2-inputs.txt",'r');
    terrain=zeros(80,80);
    for i=1:5
        fgetl(fid);
    end
    for i=6:85
        line=fgetl(fid);
        num=sscanf(line,'%d')';
        % '
        terrain(i-5,:)=num;
    end
    pattern= [3 3 1;4 5 3;3 4 3;];
    budget=200;
    fclose(fid);
end

function part1()
    clearvars,clc
    [~,terrain,pattern]=readfile();
    patterns=cell(1,8);
    for i=1:4
        patterns{i}=rot90(pattern);
        pattern=patterns{i};
    end
    pattern=flipud(pattern);
    for i=1:4
        patterns{i+4}=rot90(pattern);
        pattern=patterns{i+4};
    end
    cnt=0;
    
    large=length(pattern);
    sizes=size(terrain);
    column=sizes(2);
    row=sizes(1);
    for j=1:column-large+1
        for i=1:row-large+1
            current_array=terrain(i:i+2,j:j+2);
            for k=1:8
                if isequal(current_array,patterns{k})
                    cnt=cnt+1;
                    break
                end
            end
        end
    end
    disp(cnt)
end

function [fee,area]=seek(terrain,row,column,location,budget)
    pos_row=location(1); pos_column=location(2);
    area=0; fee=max(terrain(:))*numel(terrain);
    for i=pos_column:column
        for j=pos_row:row
            current_array=terrain(pos_row:j,pos_column:i);
            highest=max(current_array(:));
            cost=numel(current_array)*highest-sum(current_array(:));
            land = numel(current_array);
            if cost<=budget
                if  land > area
                    area = land;
                    fee = cost;
                elseif land == area
                    fee = min(fee, cost);
                else
                    do_nothing=0;
                end
            end
        end
    end
end

function part2()
    [budget,terrain,~]=readfile();
    sizes=size(terrain);
    column=sizes(2);
    row=sizes(1);
    area=0; concrete=max(terrain(:))*numel(terrain);
    for i=1:column
        for j=1:row
            [cost,land]=seek(terrain,row,column,[j,i],budget);
            if area<land
                area=land;
                concrete=cost;
            elseif area==land
                concrete=min([cost,concrete]);
            else
                do_nothing=0;
            end
        end
    end
    disp(area)
    disp(concrete)
end





