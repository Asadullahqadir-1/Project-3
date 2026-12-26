# Advanced Calculator

A calculator for the terminal, written in C++. It was my final project for the Fundamentals of Programming course.

## Features

- Addition, subtraction, multiplication and division
- Sine, cosine and tangent, with angles in degrees
- Powers and square roots
- Natural logarithms (base e)

Wrong input, dividing by zero and the log of a negative number give a clear message instead of a crash.

## Run it

```
git clone https://github.com/Asadullahqadir-1/Project-3.git
cd Project-3
g++ -std=c++17 calculator.cpp -o calculator
./calculator
```

On Windows, the last line is `calculator.exe`.

```
[1] Arithmetic
[2] Trigonometric
[3] Exponential
[4] Logarithmic
[5] Square root
[0] Exit
Your choice: 2

[1] Sine
[2] Cosine
[3] Tangent
Your choice: 1
Enter the angle in degrees: 30
Result: 0.5
```

## Test it

On Linux, macOS or Git Bash: `./test.sh`
