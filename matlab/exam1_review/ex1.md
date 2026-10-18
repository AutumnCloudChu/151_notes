1. What is an algorithm?

An algorithm has a clear input and output and contains clear steps for obtaining the output from the input.

2. How to perform type casting in MATLAB?

Use `cast(old_data, 'newtype')` to directly transform the data type.

3. How to debug a MATLAB program?

Click the line number. When running the program, it will stop at that line so that the program can be tested.

4. How to determine the type of a variable in MATLAB?

Use `whos` in the Command Window to view the variable type.

5. Why use different data types?

Different types of data have different rules. For example, booleans represent true or false, strings store text, and integers and doubles store numbers. Different tasks require different operations; only with appropriate operations can a program run correctly.

6. What are the benefits of using structures?

They can group related information, improve readability, organize multiple items, and make it easier to pass data to functions.

7. What is a boolean expression?

A Boolean expression is an expression composed of relational and logical operators such as `>`, `<`, `>=`, `<=`, `&&`, `||`, `&`, and `|`, and it evaluates to either true or false.

8. How to construct diagonal and anti-diagonal matrices?

Let `v` be an array. You can create a diagonal matrix with `v1 = diag(v)`, and an anti-diagonal matrix with `v2 = flipud(v1)`.

9. What is a conditional statement?

A conditional statement executes different actions according to different conditions. In MATLAB, these include `if-else`, `if-elseif-else`, and `switch-case-otherwise` statements.

10. Why use short-circuit operators?

They can avoid errors and make programs faster.

11. For each type of loop in MATLAB, write a short script that displays the cube of even elements and the square of odd ones (e.g., between 1 and 5 it should display: `1 8 9 64 25`).

```matlab
x = 1:5;
result = zeros(1, length(x));

for k = 1:length(x)
    if mod(x(k), 2) == 0
        result(k) = x(k)^3;
    else
        result(k) = x(k)^2;
    end
end

disp(result)
```

This outputs: `1 8 9 64 25`

12. Which type of loop is the most efficient in MATLAB?

Vectorization.

13. How to time an operation in MATLAB?

Place `tic;` before the operation and `toc;` after it.

14. In MATLAB, how to skip an iteration in a loop, or exit it?

Use `continue;` to skip the current iteration and `break;` to exit the loop.

15. What is a function?

A function is a self-contained program with its own workspace. It can receive input and return output.

16. How to define an anonymous function in MATLAB?

Use `f = @(variable_name) expression;` for example: `f = @(x) x.^2;`.

17. How to find the zeros of a mathematical function in MATLAB?

Use `fzero(f, x0)`, where `x0` is an initial guess.

18. How to generate random numbers in MATLAB?

Use `rand()` to generate random numbers in `[0,1]`, `randi()` to generate random integers, and `randperm()` to generate a random permutation.

19. From MATLAB, how to read and write a file?

Read: `fid = fopen('filename', 'permission');` and then use `fgetl(fid)` (or other file-reading commands).

Write: use `fprintf` to write data, and finally use `fclose(fid)`.

20. Explain recursion in simple terms.

Recursion is a function that calls itself to simplify the problem until it reaches a base case, then returns.

21. Use the MATLAB plot function to draw a triangle, a square, and a parallelogram.

```matlab
xlist = [...];
ylist = [...];
patch('XData', xlist, 'YData', ylist)
```

22. How to plot a mathematical function in MATLAB?

Use `fplot(f, x-range, number_of_points)`. For example:

```matlab
f = @(x) x.^2;
fplot(f, [-1, 1], 10000)
```

23. What information is provided by the `pcolor`, `contour`, and `surf` functions?

`pcolor` shows `z` values by color on the x-y plane. `contour` draws contour lines of equal height (`z`) on the x-y plane. `surf` draws a 3D surface showing `z = f(x, y)`.

24. What is the difference between interpolation and extrapolation?

Interpolation estimates values within a given range, while extrapolation estimates values outside the given range. Interpolation is generally more reliable than extrapolation.
