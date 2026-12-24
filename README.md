# Mini SIEM (C++)

A console-based mini Security Information and Event Management (SIEM) system, built as a Programming Fundamentals semester project.

## Features
- Display all security events
- Simulated login with brute-force detection (CRITICAL alert from the 3rd consecutive failed attempt)
- Add events manually with severity validation
- Search by severity or keyword
- Severity summary
- Save and load events using a text file (`events.txt`)

## Concepts Used
Structs, arrays, functions, loops, string handling and file handling.

## How to Run
With g++:

    g++ -std=c++11 mini_siem.cpp -o mini_siem
    ./mini_siem

With Visual Studio: create an empty C++ project, add `mini_siem.cpp` and press Ctrl+F5.

## Demo Login
Username: `admin`, Password: `pass123` (hardcoded for demonstration only, not secure for real use).

## Data Format
    id|timestamp|type|severity|description

## Limitations
- Maximum 100 events
- The `|` character should not be used in input fields

## Algorithm
See [ALGORITHM.md](ALGORITHM.md).

## Permission
All Rights Reserved. To use this code, first request permission by opening an issue. See [LICENSE](LICENSE).
