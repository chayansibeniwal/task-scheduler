# Task Scheduler with Priority & Dependencies

## Overview
This project implements a simple task scheduler that executes tasks based on:

- Task dependencies
- Task priorities
- Simulated execution time

The scheduler ensures that a task runs only after all its dependencies are completed.

---

## Features

- Dependency graph using adjacency list
- Cycle detection using Topological Sort
- Priority-based task execution
- Simulated task execution using sleep

---

## Project Structure


task-scheduler
│
├── src
│ └── main.cpp
│
├── tasks.json
├── README.md
└── .gitignore


---

## How to Compile


g++ src/main.cpp -o scheduler -std=c++11


---

## How to Run


scheduler


---

## Example Output


Starting task: A
Completed task: A

Starting task: B
Completed task: B

Starting task: C
Completed task: C


---

## Design Decisions

- Tasks stored using `unordered_map`
- Dependency graph stored using adjacency list
- Topological sorting used for dependency order
- Priority queue used for scheduling tasks

---

## Limitations

- Worker threads not implemented
- Tasks currently hardcoded instead of JSON input

---

## Future Improvements

- Add multi-thread worker pool
- Parse tasks directly from JSON file
- Add task retry mechanism
- Graph visualization using DOT format
