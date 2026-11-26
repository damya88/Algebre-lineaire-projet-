# Algebre-lineaire-projet-
# Linear Algebra Toolkit

## About the Project

Linear algebra is a subject I wanted to explore beyond the usual classroom exercises. While studying it, I realized that understanding the mathematical concepts is one thing, but seeing how they can be translated into actual code is another.

That curiosity led me to build this small C++ project. My goal was to take some of the concepts I encountered in linear algebra and experiment with implementing them through simple programming techniques.

This project is also a way for me to improve my problem-solving skills, strengthen my C++ fundamentals, and better understand the connection between mathematics and computer science.

## Features

The toolkit currently focuses on basic matrix operations and linear algebra concepts:

- Matrix addition and subtraction
- Scalar multiplication
- Matrix multiplication
- Matrix transposition
- Determinant calculation using Gaussian elimination
- Matrix inversion using the Gauss-Jordan method
- Solving systems of linear equations
- Checking basic matrix properties

## Technologies

- **Language:** C++
- **Compiler:** g++
- **Standard:** C++11
- **Libraries:** Standard C++ Library (STL)

## Project Structure

text
Linear-Algebra-Toolkit/
│
├── include/
│   ├── Matrix.h
│   └── LinearSystem.h
│
├── src/
│   ├── Matrix.cpp
│   ├── Determinant.cpp
│   ├── Inverse.cpp
│   ├── LinearSystem.cpp
│   └── main.cpp
│
├── tests/
├── examples/
├── README.md
└── .gitignore


Then run the executable:

bash
./LinearAlgebra

On Windows using Git Bash, you may need:

bash
./LinearAlgebra.exe


## What I Learned

Working on this project gave me the opportunity to practice:

- Organizing a C++ project into header and source files.
- Using classes and objects to represent mathematical structures.
- Working with vectors to store matrix elements.
- Translating mathematical algorithms into programming logic.
- Handling different matrix dimensions and mathematical conditions.
- Thinking about numerical methods and precision.

## Future Improvements

There are still things I would like to improve as I learn more, such as:

- Adding more test cases.
- Improving input validation and error handling.
- Supporting more advanced matrix operations.
- Making the numerical calculations more reliable.
- Improving the overall user experience.

## Final Note

This is a learning project, and I see it as a starting point rather than a finished mathematical library. I wanted to challenge myself to implement concepts I had studied in a different way, understand the logic behind the algorithms, and learn through building something practical.