# Smart Task Scheduler in C

A command-line based **Task Scheduler** written in C using data structures that manages tasks with priority handling, category filtering, deadlines, and dynamic priority adjustments.

---

### Pre-requisites / OS Requirements
- Any Linux-based OS or Windows with GCC (like MinGW or WSL)
- GCC compiler

### Installation
1. **Copy the files** anywhere in your user folder.
2. **Open terminal** and navigate to the folder.

### Compile & Run

```bash
gcc task_scheduler.c
./a.out
```

---

## Features

- Add new tasks with ID, name, priority, deadline, category
- View tasks in clean table format
- Mark tasks as complete (by ID)
- Automatically adjust task priorities after deletion
- Move a task from one priority to another
- Filter tasks by category
- Fully menu-driven interface

---

## Menu Options

1. Add Task  
2. View Next Task  
3. Complete Task  
4. Display All Tasks  
5. Filter Tasks by Category  
6. Change Task Priority  
7. Exit

---

## Author

Developed by: Tanishka Sirohi  
Data Structures Mini Project  

---

### Sample Session:

```
--- Welcome to Smart Task Scheduler ---
What would you like to do!?
1 - Add Task
2 - View next task
3 - Complete Task
4 - Display Tasks
5 - Filter Tasks by Category
6 - Change priority of a task
7 - Exit
1
Enter Task ID: 101
Enter Task Name: Finish Report
Enter Priority (lower = higher priority): 1
Enter Deadline: 2025-05-02
Enter Category: Work
Task inserted successfully.

1
Enter Task ID: 102
Enter Task Name: Buy Groceries
Enter Priority (lower = higher priority): 2
Enter Deadline: 2025-05-01
Enter Category: Personal
Task inserted successfully.

4

+------+----------------------+----------+------------+------------------+
| ID   | Task Name            | Priority | Deadline   | Category         |
+------+----------------------+----------+------------+------------------+
| 101  | Finish Report        | 1        | 2025-05-02 | Work             |
| 102  | Buy Groceries        | 2        | 2025-05-01 | Personal         |
+------+----------------------+----------+------------+------------------+

2
Next task: ID: 101 | Name: Finish Report | Priority: 1 | Deadline: 2025-05-02 | Category: Work

5
Enter category to filter: Work
Tasks in category: Work
ID: 101 | Name: Finish Report | Priority: 1 | Deadline: 2025-05-02 | Category: Work

3
Enter the id of the task to be marked as complete
101
Task with ID 101 marked as complete and removed.
```

This session adds two tasks, displays them, filters by category, and marks one complete.
