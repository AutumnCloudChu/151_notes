
function outcome=ackermann(m,n)
    if m==0 && n>=0
        outcome=n+1;
    elseif m>0 && n==0
        outcome=ackermann(m-1,1);
    elseif m>0 && n>0
        outcome=ackermann(m-1,ackermann(m,n-1));
    else
        do_nothing=0;
    end
end

function main()
    clearvars,clc
    outcome=ackermann(3,4);
    disp(outcome)
end

main()