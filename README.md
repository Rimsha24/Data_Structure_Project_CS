# Smart Parking Management System

A console-based C++ project that manages five parking slots, places overflow vehicles in a waiting queue, and keeps a history of recent exits.

## Features

- Park a vehicle when a slot is available.
- Add a vehicle to a FIFO waiting queue when the lot is full.
- Assign the next waiting vehicle to a freed slot.
- Display occupied slots and waiting vehicle numbers.
- Show the most recent vehicle that exited.
- Reject a duplicate vehicle number already parked or waiting.

## Limits

- Parking capacity: 5 vehicles.
- Waiting queue capacity: 20 vehicles.
- Exit history capacity: 20 vehicle numbers.
- Owner names are read as one word because the program uses `cin >> owner`.
- Data stays in memory and resets when the program closes.

## Compile and run

With GCC or MinGW:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp -o smart_parking
./smart_parking
```

With Microsoft Visual C++ Developer Command Prompt:

```bat
cl /EHsc /std:c++14 main.cpp
main.exe
```

Choose `0` from the menu to exit.

## Project files

- `main.cpp`: supplied C++ source code.
- `Smart_Parking_Project_Report.pdf`: English project report with a source-code appendix.

## Verification note

The source was reviewed for its control flow and data structures. This workspace did not have a C++ compiler installed, so a compiled run could not be performed here. Use the commands above with a local C++ compiler.
