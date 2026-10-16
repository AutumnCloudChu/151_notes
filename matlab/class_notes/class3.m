clearvars, clc;

%%

% function
% example1
% give a array and return the mean and standard deviation of that array

function [mean,stdev]=function1(x)
    mean = subfunction1(x);
    stdev=sqrt(sum((x-mean).^2/numel(x)));
end
        

function a=subfunction1(x)
    a=sum(x)/numel(x);
end

[m,s]=function1([1 2 3 4 6 7]);
disp(m)
disp(s)

% command window can only know functions who have same name with file name

%%
% Recursion

% example1 logstar

% algorithm:
% input: a given number x
% output: logstar(x)

% function
% if x<=1: logstar(x)=0
% else logstar(x)=1+logstar(log2(x))
% end

function x=logstar(x)
    if x<=1
        x=0;
    else 
        x=1+logstar(log2(x));
    end
end
x=logstar(5);
disp(x);

% example2 sleep story

% example3 digit



