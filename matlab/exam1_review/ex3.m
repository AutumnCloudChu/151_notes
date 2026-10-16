clearvars,clc
rate=0.024;
ben10=10000;

initial=ben10/((rate+1)^10);
ben=initial;
fid=fopen('file.txt','w');
for i=1996:2015
    fprintf(fid,'%d',i);
    ben=ben*(1+rate);
    fprintf(fid,' %.3f \n',ben);
end
fclose(fid);

