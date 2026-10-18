clearvars,clc

%%
% exercise1
function add()
    numbers=input('input two numbers: ','s');
    num_list=sscanf(numbers,'%d');
    disp(sum(num_list))
end

add()

%%
% structures
% example1
car=struct();
car.color='r';
car.size=[1,2];

% example2
student(1)=struct('name','iris num', 'gender','female',...
'marks',[30 65 42]);
student(2)=struct('name','jessica wen','gender','female',...
'marks',[98 87 73]);
student(3)=struct('name','paul wallace','gender','male',...
'marks',[65 72 68]);

[~,i]=max([student(1:3).marks]);
disp(student(ceil(i/3)).name)

%%
% 2D plotting

% line
x=[1,2,3,4,7];
plot(x)

% set index
y=[1,3,4,5,6];
plot(x,y)

% function
f=@(a) a.^2;
fplot(f,[-1,1])

% example1
axis equal
y=exp(0:0.1:20); plot(y);
x=(0:0.1:20); y=exp(x);plot(x,y);
x=(-4:0.1:4); y=exp(-x.^2); plot(x,y,'-or');% -:solid line o:circle r:red
hold on;
%fplot('2*exp(-x^2)',[-44]);
fplot(@(x)2.*exp(-x.^2))
hold off;
f=@(x)sin(1./x);
fplot(f,[0 0.5])
hold;
fplot(f,[0 0.5],10000,'--r') % 10000:10000 points in this interval is calculated

% example2
% x=...t, y=...t and y=f(x)
t=0:0.01:2*pi;
x=sin(2.*t)+1;
y=cos(t.^2);
plot3(x,y,t);

%%
% 3D plotting

% Process 3D plotting:
% Define the function
% Set up a mesh
% Display the function

% Display functions:
% Contour: contour(x,y,z)
% Color map: pcolor(x,y,z)
% 3D view: surf(x,y,z)

% example1
[x,y]=meshgrid(-4:0.1:4); % generate x-y network array
z=(x.^2-y.^2).*exp(-(x.^2+y.^2)); % calculate z
surf(x,y,z)
% pcolor(x,y,z), reflect z''s value by color on the x-y network
pcolor(x,y,z);

% generate equal-height graph, for example, contour(x,y,z,10), draw 10 equal-height
% lines
contour(x,y,z);

% 3D-curve graph
surf(x,y,z);

% network, without color filled
mesh(x,y,z)

% make the color changes smoother
shading interp;

% set the color to gray
colormap gray;

%%
% more plotting
% 2D
x=(1:0.2:2);
y=[1 2 3 4 5 6];
bar(x,y)

% horizontal bar graph
barh(x,y)

% pie chart
pie(y)

% 3D
bar3(x,y)
bar3h(x,y)
pie3(y)

% other useful functions
% polar(theta,r,'--r') to draw functions in r-theta way

% subplot can draw many graphs
subplot(2,2,1)
plot(x,exp(y))
subplot(2,2,[3 4])
plot(x,y)

%%
% interpolation

% Goals of interpolation:
% Draw  a curve through known data points
% Use this curve to approximate unknown values in other points
% 2D: interp1(x,y,x0,'method')
% 3D: interp2(x,y,z,x0,y0,'method')
% extrapolation: interp1(x,y,x0,'method','extrap') when x0 is out of the
% range

% example
X=(0:3:20); Y=[12 15 14 16 19 23 24];
% get what is y when x=4.1 according to x,y and method in ''
interp1(X,Y,4.1,'linear')
extrap
plot(X,Y,'*')
hold;
xi=[4.1 5 .38 .212 .6];
yi=interp1(X,Y,xi,'spline');
plot(xi,yi,'or');