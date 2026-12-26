
# C++ Quiz Game

A timed multiple-choice quiz game developed using C++.

## Description

This project is a command-line quiz game where players answer multiple-choice questions within a selected time limit.

Players can choose the difficulty level, time limit for each question, and number of questions.

## Technologies Used

- C++
- Standard Template Library (STL)
- Multithreading
- Atomic Variables

## Features

- Three difficulty levels: Easy, Medium, and Hard.
- Customizable time limit: 10, 20, or 30 seconds.
- Choose between 10, 20, or 30 questions.
- Automatic answer checking.
- Score tracking.
- Timer for each question.

## Concepts Applied

- Structures (struct).
- Vectors.
- Functions.
- Threads and atomic variables.
- Conditional statements and loops.
- Time management using chrono.

## How to Run

Compile using a C++11-compatible compiler:

```bash
g++ main.cpp -o quiz -std=c++11 -pthread
```

Run:

```bash
./quiz
```

## What I Learned

- Working with C++ multithreading.
- Using threads and atomic variables.
- Managing time limits with chrono.
- Organizing data using structures and vectors.
- Implementing interactive quiz logic.
- Handling user input and tracking scores.
