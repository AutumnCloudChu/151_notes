/*
define constant variables use UPPERCASE
variable names cannot exceed 31 characters
variable names can start with _ or a character
variables starting with _ are 'hidden'
never use global variables in this class
*/

/*
data types:
int, void(valueless type), char(character)
float(single precision), double(double precision)
char types: signed char and unsigned char
int: short int, signed short int, unsigned short int, ...int, ...long int,...long long int
double: long double
others:static, const, register, extern, volatile
*/

/*
strings are viewed as arrays of charaters
Characters are enclosed in single quotes,e.g. char a='a';
Strings are enclosed in double quotes,"..."
Character are encoded using the American Standard Codes for Information Interchange(ASCII)
*/

#include <stdio.h>
int main(){
    printf("%d %f\n",7/3,7.0/3);
    // %d is for int and %f is for double
}