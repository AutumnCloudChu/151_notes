clear
clc
%%
clearvars
%%
%initialise the constants
r=1.496*10^11; c=4.379*10^9;G=6.674*10^-11;
T=365*24*3600;

%compute the volumn of the sun
V=4*pi/3*(c/(2*pi))^3; 

%compute the mass of the sun
M=4*pi^2*r^3/(G*T^2);

%compute the density
M/V

%comments are needed and important

%%
%first script
num1 = input("input number1:");
num2 = input("input number2:");
sum = num1 + num2;
disp(sum)

%%

%create a matrix, which contains numbers from 1 to 22, and the is 3
[1:3:22]

%the step by default is 1
[1:7]

%create a array
[1,2,3;4,5,6]

%create a array from 3 to 6, and space from 3 to 6 is equally devided
%to 6 pieces
linspace(3,6,6)

%create a array consists of only 0
zeros(2,3)

%create a array consists of only 1
ones(3,2)

%%

%create a 5*5 magic array
a=magic(5);

%another a is put beside by the a
magic2column = [a,a]

%another a is put down by the a
magic2row = [a;a]

%delete the column 3 of a
a(:,3)=[]

%let the row 3 of new a become [1,2,3,4]
a(3,:)=[1,2,3,4]

%let the row 3 of new a become [3,4,3,4],"..."enables we type more lines
%and be regarded as in a single line
a(3,1:2)...
    =[3,4]

%figure out the first row of a
a(1,:)

%figure out the third column of a
a(:,3)

%find what the (3,2) is in a
a(3,2)

%use a single number to find, it's from column to row, up to down, left to
%right
a(6)

%%

a=magic(5)

%the inverse of a
a'

b=ones(5);

%array multiple : elements by elements
b.*a

%matrix multiple:linear algebra operation, by default
b*a

%array is calculated elements by elements and have to add a "." left by the
%mathematical operators

%another example
a.^(b+1)

%%

s=[2,7,9,7;3,1,5,6;8,1,2,5]

%column 1 and 4
s(:,[1,4])

%(2,3),(1,3);(2,1),(3,1)
s([2,3],[3,1])

%exhibit all the elements in s in a 12*1 array
s(:)

%make s upside down
flipud(s)

%make s left side right(put the most left column to the most right column)
fliplr(s)

%end means the last
s(:,end)
s(end,:)

%add all the elements in s by column and return a 1*4 array
sum(s)
sum(s')

% 2 means add by row and return a 3*1 array
sum(s,2)
