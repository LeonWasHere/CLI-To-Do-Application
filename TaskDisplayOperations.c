/*
PROG2007 
Individual Project - Winter 2025
Name: Leon Wasiliew (W0496661)
Date: 2025-04-08
Purpose: To write a file containing functions to display tasks. 
- Displaying all tasks
- Displaying tasks due today
- Displaying overdue tasks
*/

// #include <stdio.h>  // Standard Library for input and output functions (e.g., printf, fgets, fprintf)
// #include <stdlib.h> // Standard Library for memory management and utility functions (e.g., malloc, calloc, realloc, free)
// #include <string.h> // Standard Library for string manipulation and functions (e.g., strcpy, strcmp, strcspn)
#include "task.h" // User-Defined Header File for constants, "Task" data structure, and function prototypes for the To-Do List

//=================================================================================================================================================

/*
Function: To display all tasks in the array of tasks. 
Purpose: This function iterates through the task list and prints the task details (ID, title, description, due date, status). 
Parameters: 
--> Task *taskArray: Pointer to the array of tasks. 
--> int taskCount: Total number of tasks in the array. 
IMPORTANT: 
--> If no tasks exists, then a message is displayed informing the user that no tasks exist. 
--> Each task is seperated with a newline (\n) to make it easier to read. 
*/
void displayAllTasks(Task *taskArray, int taskCount) {
    // Check if there are tasks available to display
    if (taskCount == 0) { 
        printf("No tasks to display.\n");
        return; // Exit the function early if no tasks exist
    }

    printf("\n*** All Tasks ***\n"); // Indicator that all tasks are displayed
    for (int i = 0; i < taskCount; i++) { // Loop through the task list
        printf("ID: %d\n", taskArray[i].id); // Display task ID
        printf("Title: %s\n", taskArray[i].title); // Display task title
        printf("Description: %s\n", taskArray[i].description); // Display task description
        printf("Due Date: %s\n", taskArray[i].dueDate); // Display task due date
        printf("Status: %s\n", taskArray[i].status); // Display task status
        printf("-------------------------------\n"); // Task seperator for readability
    }
}

//=================================================================================================================================================

/*
Function: To display tasks in the array of tasks that are due today. 
Purpose: This function filters tasks based on their due date, prints task details (ID, title, description, status). 
Parameters: 
--> Task *taskArray: Pointer to the array of tasks. 
--> int taskCount: Total number of tasks in the array. 
IMPORTANT: 
--> If no tasks are due today, then a message is displayed informing the user that no tasks are due today.
--> Relies on the helper function getCurrentDate() to determine today's date. 
*/
void displayTasksDueToday(Task *taskArray, int taskCount) {
    char today[MAX_DATE]; // Buffer to store today's date
    getCurrentDate(today, MAX_DATE); // Receive the current date in YYYY-MM-DD format

    int taskFound = 0; // Flag to track if any tasks are found

    printf("\n*** Tasks Due Today (%s) ***\n", today); // Indicator that all tasks are displayed that are due today
    for (int i = 0; i < taskCount; i++) { // Loop through the array of tasks 
        if (strcmp(taskArray[i].dueDate, today) == 0) { // Compare task due date with today's date
            printf("ID: %d\n", taskArray[i].id); // Display task ID
            printf("Title: %s\n", taskArray[i].title); // Display task title 
            printf("Description: %s\n", taskArray[i].description); // Display task description
            printf("Status: %s\n", taskArray[i].status); // Display task status
            printf("-------------------------------\n"); // Task seperator for readability
            taskFound = 1; // Mark that a task was found
        }
    }

    if (!taskFound) { // If no tasks match today's date (No tasks due today)
        printf("No tasks due today.\n");
    }
}

//=================================================================================================================================================

/*
Function: To display tasks in the array of tasks that are overdue. 
Purpose: This function filters tasks based on their due date and status, prints task details (ID, title, description, status). 
Parameters: 
--> Task *taskArray: Pointer to the array of tasks. 
--> int taskCount: Total number of tasks in the array. 
IMPORTANT: 
--> If no tasks are due today, then a message is displayed informing the user that no tasks are overdue.
--> Relies on the helper function getCurrentDate() to determine today's date. 
--> Tasks with the status "Completed" are excluded even if their due date is in the past.
*/
void displayOverdueTasks(Task *taskArray, int taskCount) {
    char today[MAX_DATE]; // Buffer to store today's date
    getCurrentDate(today, MAX_DATE); // Receive the current date in YYYY-MM-DD format

    int taskFound = 0; // Flag to track if any tasks are found

    printf("\n*** Overdue Tasks (Before %s) ***\n", today); // Indicator that all tasks are displayed that are overdue
    for (int i = 0; i < taskCount; i++) { // Loop through the array of tasks
        if (strcmp(taskArray[i].dueDate, today) < 0 && strcmp(taskArray[i].status, "Completed") != 0) { // Check for overdue tasks
            printf("ID: %d\n", taskArray[i].id); // Display task ID
            printf("Title: %s\n", taskArray[i].title); // Display task title
            printf("Description: %s\n", taskArray[i].description); // Display task description
            printf("Due Date: %s\n", taskArray[i].dueDate); // Display task due date
            printf("Status: %s\n", taskArray[i].status); // Display task status
            printf("-------------------------------\n"); // Task seperator for readability
            taskFound = 1; // Mark that a task was found
        }
    }

    if (!taskFound) { // If no tasks match today's date (No tasks overdue)
        printf("No overdue tasks.\n");
    }
}

//=================================================================================================================================================