function check(A,B,C)
    n=length(A);
    R=randi([0,1],n,1);
    M=A*(B*R)-C*R;
    if sum(sum(M),2)~=0
        disp('A*B~=C')
    else
        disp('A*B=C');
    end
end

function main()
    clearvars,clc
    A=input('input A: ');
    B=input('input B: ');
    C=input('input C: ');
    check(A,B,C)
end

main()