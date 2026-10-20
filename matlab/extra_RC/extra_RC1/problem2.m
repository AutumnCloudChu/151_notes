% part2
main()

function matrix=fill(matrix,num)
    if size(matrix, 1) == 2
        matrix(matrix == 0) = num;
        return
    end
    len=sqrt(numel(matrix))/2;
    rows=[len,1,len,1];
    columns=[len,len,1,1];
    sub_matrix={matrix(1:len,1:len),matrix(len+1:end,1:len),matrix(1:len,len+1:end),matrix(len+1:end,len+1:end)};
    for i=1:4
        current_matrix=sub_matrix{i};
        if all(current_matrix(:) == 0)
            current_matrix(rows(i),columns(i))=num;
            sub_matrix{i}=current_matrix;
        end
    end    
    for j=1:4
        current_matrix=sub_matrix{j};
        current_matrix=fill(current_matrix,num+1);
        num=num+(numel(matrix)/4-1)/3;
        sub_matrix{j}=current_matrix;
    end
    matrix=[sub_matrix{1},sub_matrix{3};sub_matrix{2},sub_matrix{4}];
end

function main()
    clearvars,clc
    n=input('input the number of n: ');
    matrix=zeros(2^n,2^n);
    pos=randi([1,2^n],1,2);
    matrix(pos(1),pos(2))=-1;
    matrix=fill(matrix,1);
    disp(matrix)
end
