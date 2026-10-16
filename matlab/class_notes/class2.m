clearvars, clc

%%

% Comparative operators:
% Less than: <
% Less or equal: <=
% Greater than: >
% Greater or equal: >=
% Equal to: ==
% Not equal to: ~

% Logical operators:
% And: &
% Or: |
% Not: ~
% Xor: xor(·,·)

% A iff B, then A && B
% A only if B is false, the A || B

% A && B means if A false, B won't be considered
% However, for A&B, both A and B are considered though A might be false

%%
% if-else

k=input('Pressa key:', 's');%regard k as a string('s')
if k>='0' &&k<='9'
    disp('Digit')
else
    disp('Not adigit')
end

% bad! don't abuse strings

%%
% switch

i=input('1. CNY, 2.USD:');% Replace strings with numbers
switch i
    case 1
        disp('CNY')
    case 2
        disp('USD')
    otherwise
        disp('Nosuchcurrency')
end

% switch is better than if when cases are fixed and few

%%

% Loops
% Vectorizing loops For loops and While loops
% For loops are better than while loops, if can, don't use while loops
% Preference ordered: Vectorizing > For > While

%%
% while example

% a calculator
i=1;

% ask to input sth like "1+1" "5*978"
o=input('Input a basic arithmetic operation:','s');

% o is a string and o(i) is to find character in the i position of o
% to find where the first number ends (at position i)
while (o(i)>= '0' && o(i)<= '9') 
    i =i+1 ;
end

% to make the string become numbers (str2num)
n1=str2num (o(1:i-1)) ; 
n=o(i) ; 
n2=str2num (o(i+1:end)) ;

% calculate, and print the outcome
switch n
    case '+', n1 + n2
    case '-', n1 - n2
    case '*', n1 * n2
    case '/', n1 / n2
    otherwise,disp('Nota basic arithmetic operation')
end

%%
% for loops 

% example
a=[];
for i=0:2:100 % i= begin: step length: final
    a=[a i] 
end 
%%
% why while and even loops are not preferenced

a=zeros(1,100000000); i=1;

% while time cost
tic; 
while i<=100000000
    a(i)=2*(i-1); 
    i=i+1; 
end
toc;

a=zeros(1,100000000);

% for time cost
tic; 
for i=1:100000000
    a(i)=2*(i-1); 
end
toc;

% matrix time cost
tic; 0:2:199999999; toc

%%
% More advanced loop commands:
% Directly jump to the next iteration: continue
% Exit the loop early: break

% example
cnt=0;
e={0,2,4,6,8}; 
o={1,3,5,7,9};
w=input('Input a vector of digits:');
for i=1:length(w)
    switch w(i)
        case e
            continue;%go to the next round
        case o
            cnt=cnt+1;
        otherwise
            break;
    end 
end
disp(cnt)

%%
% Arrays are stored linearly inside memory:
%  Row first: elements are read by row
%  Column first: elements are read by column
% MATLAB uses the column-major order
% When using MATLAB the column should be in the outer loop

A=zeros(5);

% example
tic;
for col = 1:3       
    for row = 1:2   
        A(row,col);
    end
end
toc;
% is more recommended than
tic;
for row = 1:2
    for col = 1:3
        A(row,col);
    end
end
toc;

%%
% Access elements depending on a logical mask:
% Generate a logical array depending on some condition
% Apply a transformation only on a 1 in the logical array

% example
A=magic(5); 
B=A>10;
A(B)=0 % let the elements in a who obeys B to be 0

%%
% another example

a=input('Vector:')

% generate a matrix called b which size is same to a and check if those elements are odd or even
b=(mod(a,2)==0) 

% let all elements in a square first
c=a.^2

% for same position in a,b,c, where that element in b is 0, let it cube
c(~b)=a(~b).^3

% finally, square elements when they are odd and cube when they are even