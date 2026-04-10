/*
PROG2007 
Individual Project - Winter 2025
Name: Leon Wasiliew (W0496661)
Date: 2025-04-08
Purpose: To write a file containing functions to manage file operations. 
- Writing tasks to a file 
- Loading tasks from a file
*/

// #include <stdio.h>  // Standard Library for input and output functions (e.g., printf, fgets, fprintf)
// #include <stdlib.h> // Standard Library for memory management and utility functions (e.g., malloc, calloc, realloc, free)
#include "task.h" // User-Defined Header File for constants, "Task" data structure, and function prototypes for the To-Do List

//=================================================================================================================================================

/*
Function: To save tasks to the specified file in write mode if it exists, or create it if it does not exist.
Purpose: This function writes the current list of tasks into a file to ensure persistence across program runs.
Parameters:
--> Task *taskArray: Pointer to the array of tasks.
--> int taskCount: Total number of tasks in the array. 
--> const char *filename: Name of the specified file where tasks will be saved.
IMPORTANT: 
--> Each task is written in the format: ID|Title|Description|DueDate|Status.
*/
void writeTasksToFile(Task *taskArray, int taskCount, const char *filename) {
    FILE *filePtr = fopen(filename, "w"); // Open file in "w" (write) mode
    if (filePtr == NULL) { // Check if the file could not be opened
        printf("Error: File '%s' could not be opened for writing.\n", filename);
        return; // Exit the function
    }

    for (int i = 0; i < taskCount; i++) { // Loop through each tasks in the array
        fprintf(filePtr, "%d|%s|%s|%s|%s\n", // Write task id, task title, task description, task due date, task status in the specified format
            taskArray[i].id, taskArray[i].title, taskArray[i].description, taskArray[i].dueDate, taskArray[i].status);
    }

    fclose(filePtr); // Close the file after writing (IMPORTANT)
    printf("Task saved to file '%s' successfully.\n", filename);
}

//=================================================================================================================================================

/*
Function: To loads tasks from the specified file in read mode if it exists.
Purpose: This function reads tasks from a file and loads them into a dynamically allocated task array.
Parameters:
--> Task **taskArray: Pointer to the dynamic array of tasks (can be resized).
--> const char *filename: Name of the specified file from which tasks will be loaded.
Returns:
--> int: Total number of tasks loaded from the file.
IMPORTANT: 
--> Tasks are expected to be stored in the format: ID|Title|Description|DueDate|Status.
--> If the file is NOT found, then the program initializes an empty list.
*/
int loadTasksFromFile(Task **taskArray, const char *filename) {
    FILE *filePtr = fopen(filename, "r"); // Open file in "r" (read) mode
    if (filePtr == NULL) { // Check if the file could not be opened
        printf("No saved task file '%s' found. Starting with an empty task list.\n", filename);
        return 0; // Return 0 tasks as that is the number of tasks loaded
    }

    int taskCount = 0; // Initialize task count
    int capacity = 10; // Initial allocation for the task array
    *taskArray = (Task *)malloc(capacity * sizeof(Task)); // Allocate memory for the task array
    if (*taskArray == NULL) { // Check if the memory allocation failed
        printf("Error: Memory allocation failed while loading tasks!\n");
        fclose(filePtr); // Free allocated memory
        return 0; // Return 0 tasks as that is the number of tasks loaded
    }

    Task currentTask; // Temporary variable to store the current task
    while (fscanf(filePtr, "%d|%49[^|]|%99[^|]|%10[^|]|%24[^\n]\n", // Read task id, task title, task description, task due date, task status in the specified format
        &currentTask.id, currentTask.title, currentTask.description, currentTask.dueDate, currentTask.status) == 5) { // Ensure all 5 fields are successfully read
        // No need for %s format specifier as it stops at whitespace, and not at '|'.

        if (taskCount >= capacity) { // Check if the array needs resizing
            capacity *= 2; // Double the capacity
            Task *tempArray = realloc(*taskArray, capacity * sizeof(Task)); // Resize the task array with the realloc() function
            if (tempArray == NULL) { // Check if the memory allocation failed
                printf("Error: Memory allocation failed!"); 
                break; // Exit the loop without freeing already loaded tasks
            }
            *taskArray = tempArray; // Update the pointer to the resized array
        }
        (*taskArray)[taskCount++] = currentTask; // Add the task to the array and increment the count
    }

    fclose(filePtr); // Close the file after reading (IMPORTANT)
    printf("Loaded %d tasks from the file '%s'.\n", taskCount, filename);
    return taskCount; // Return the total number of tasks loaded
}

//=================================================================================================================================================