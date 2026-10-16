n=input('give a odd number:');
square=zeros(n);
square(1,(n+1)/2)=1;
x=1;y=0.5*(n+1);
for i=2:n^2
    if y+1>n && x-1>0
        y=1;x=x-1;
        square(x,y)=i;
    elseif x-1<1 && y+1<=n
        x=n;y=y+1;
        square(x,y)=i;
    elseif x-1<1&&y+1>n
        if square(n,1)~=0
            x=x+1;
            square(x,y)=i;
        else
            x=n;y=1;
            square(x,y)=i;
        end
    else
        if square(x-1,y+1)~=0
            x=x+1;
            square(x,y)=i;
        else
            x=x-1;y=y+1;
            square(x,y)=i;
        end
    end
end
disp(square)
        