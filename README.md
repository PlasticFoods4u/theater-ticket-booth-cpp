# Automated Ticket Booth (C++)

A console-based theater ticket booth and seat-reservation program built in C++.
This project was created while learning C++ fundamentals and focuses on group size and age-tier pricing, input validation, 2D arrays, loops, functions, and pass-by-reference.

## Features
- Group size validation and early exit on invalid/non-positive group size
- Age-tier breakdown (kids under 5 free, seniors 65+ at $10, adults at $20)
- Automatic total ticket price calculation
- 5x10 theater seat grid (`A`–`E` rows, `0`–`9` columns) with row-weighted random initial occupancy (`rand()` and `srand()`)
- Interactive seat selection for each member of the group (`[ ]` available, `[x] ` taken, `[Y] ` chosen by user)
- Input validation for non-numeric inputs (`cin_guard`), short/out-of-range seat codes, already-taken seats, and duplicate picks
- Live updated seat map display after each seat selection
- Final itemized bill summary showing total headcount, only non-zero kid/senior lines, chosen seats, and total price

## Technologies and Concepts Used
- C++ (`<iostream>`, `<cstdlib>`, `<cctype>`, `<ctime>`, `<string>`)
- Functions and function prototypes
- Pass-by-reference (`int&`) and array passing
- `do-while` and `while` loops
- Conditional statements (`if / else if`)
- 1D and 2D arrays (`string`, `char`, `int`)
- ASCII character mapping (`toupper()`, `- 'A'`, `- 48`)
- Random number generation (`srand(time(0))`, `rand()`)
- Input stream error recovery (`cin.clear()`, `cin.ignore()`)

## Program Flow
1. Enter group size (invalid or zero/negative values exit or re-prompt based on your check)
2. Enter number of seniors (65+), kids (under 5), and adults within remaining group capacity
3. View total individual count and calculate ticket cost
4. View the theater seating grid and pick a seat code (e.g., `A1`) for each group member
5. View the updated seat map after each pick
6. Review the final bill with active age tiers, selected seats, and total price

## What I Learned
During this project I practiced:
- Validating `cin` failures and keeping user inputs within valid bounds
- Mapping user seat codes like `A1` to 2D array row and column indices
- Tracking seat states across multiple group picks without re-randomizing the map
- Keeping output clean by conditionally displaying optional receipt lines
- Splitting program tasks into helper functions (`cin_guard`, `print_arr`, `print_2d_arr`, `billing`)

## Project Goal
This project was built as part of my journey learning C++ and computer science fundamentals.
Rather than rebuilding the project every time I learn something new, I plan to revisit and improve it as I continue learning. This repository serves as a record of my progress and shows how my programming skills change over time.

## How to Run
1. Download or clone the source code
2. Compile using a C++ compiler (e.g., `g++ -std=c++17 main.cpp -o ticket_booth`)
3. Run the executable
4. Follow the on-screen prompts to enter your group, pick seats, and view your bill
5. or you can use the online compiler link https://onlinegdb.com/BZV7g1p8i

## Author
Created as a personal learning project while studying C++.
This project represents an early milestone in my programming journey and will continue to evolve as I learn more concepts.
