/*
PROG2007 
Individual Project - Winter 2025
Name: Leon Wasiliew (W0496661)
Date: 2025-04-08
Purpose: To write a file containing functions to manage task operations. 
- Adding new tasks to the task array
- Deleting tasks by their ID
- Modifying tasks by their ID
*/

// #include <stdio.h>  // Standard Library for input and output functions (e.g., printf, fgets, fprintf)
// #include <stdlib.h> // Standard Library for memory management and utility functions (e.g., malloc, calloc, realloc, free)
// #include <string.h> // Standard Library for string manipulation and functions (e.g., strcpy, strcmp, strcspn)
#include "task.h" // User-Defined Header File for constants, "Task" data structure, and function prototypes for the To-Do List

//=================================================================================================================================================

/*
Function: To add tasks to the task array, which will then be saved by storing them in the file.
Purpose: This function allows the user to add multiple tasks by providing necessary task details. 
Paramteters: 
--> ask **taskArray: Pointer to the dynamic array of tasks (will be reaized if necessary). 
--> int *taskCount: Pointer to the current count of tasks in the array (will be updated).
Returns: 
--> int: Number of tasks successfully added to the list (0 indicated none).
IMPORTANT: 
--> The user can input '0' to exit the process of adding tasks and return to the menu. 
--> Memory is dynamically reallocated with the realloc() function for new tasks. 
*/
int addTask(Task **taskArray, int *taskCount) {
    int newTaskCount = 0;   // Initialize the count of new tasks
    int tasksAdded = 0; // Track how many tasks are successfully added

    // Prompt the user for the number of tasks to add
    while (1) {
        printf("\nPlease enter how many tasks you would like to add: ");

        char input[10]; // Buffer to store user input
        fgets(input, sizeof(input), stdin); // Read input from the user using fgets() to allow better validation

        // Use sscanf to parse input into an integer (newTaskCount)
        if (sscanf(input, "%d", &newTaskCount) != 1 || newTaskCount < 0) {
            printf("Invalid Input! Please enter a numeric value greater or equal to 0.\n");
            continue; // Skip the current iteration and retry input
        }

        // Handle '0' as a valid input to return to the menu
        if (newTaskCount == 0) {
            printf("User entered '0'! Returning to menu...\n");
            return 0; // Return 0 as number of tasks added is 0
        }

        break; // Exit the loop if valid input has been received
    }

    // Resize the memory of the array for the new tasks
    Task *tempArray = realloc(*taskArray, (*taskCount + newTaskCount) * sizeof(Task));
    if (tempArray == NULL) { // Check if memory reallocation failed
        printf("Error: Memory reallocation failed! Cannot add any tasks.");
        printf("Returning to menu.\n");
        return 0; // Return 0 as number of tasks added is 0 due to memory allocation failure
    }

    *taskArray = tempArray; // Assign the reallocated memory

    for (int i = 0; i < newTaskCount; i++) { // Loop through the number of tasks to be added
        Task *currentTask = &(*taskArray)[*taskCount + i]; // Point to the current task in the dynamic array
        currentTask->id = *taskCount + i + 1; // Assign a unique ID to the current task (cannot be below 0)

        printf("\n*** Adding Task #%d ***\n", currentTask->id);

        // Title input
        do{
            printf("\nPlease enter the title: ");
            fgets(currentTask->title, MAX_TITLE, stdin); // Read the title input using fgets() to include whitespace
            removeNewline(currentTask->title); // Remove the trailing character in title with the helper function
            if (strlen(currentTask->title) == 0) { // Check if the title input is empty
                printf("Invalid Input! Title cannot be empty.\n");
            }
        } while (strlen(currentTask->title) == 0); // Repeat the do-while loop until a valid title is entered

        // Description input
        do {
            printf("\nPlease enter the description: ");
            fgets(currentTask->description, MAX_DESCRIPTION, stdin); // Read the description input using fgets() to include whitespace
            removeNewline(currentTask->description); // Remove the trailing character in description with the helper function
            if (strlen(currentTask->description) == 0) { // Check if the the description is mpty
                printf("Invalid Input! Description cannot be empty.\n");
            }
        } while (strlen(currentTask->description) == 0); // Repeat the do-while loop until a valid description is entered


        // Due Date input
        do {
            printf("\nPlease enter the due date (YYYY-MM-DD): ");
            fgets(currentTask->dueDate, MAX_DATE, stdin); // Read the due date input using fgets() to allow for consistency and validation
            removeNewline(currentTask->dueDate); // Remove the trailing character in due date with the helper function
            if (!validateDueDate(currentTask->dueDate)) { // Validate the due date format YYYY-MM-DD using the helper function
                printf("Invalid Input! Wrong date format.\n");
            }
        } while (!validateDueDate(currentTask->dueDate)); // Repeat the do-while loop until a valid due date is entered

        // Status input
        do {
            printf("\nPlease enter the status (In Progress or Completed): ");
            fgets(currentTask->status, MAX_STATUS, stdin); // Read the status input using fgets() to include whitespace
            removeNewline(currentTask->status); // Remove the trailing character in status with the helper function
            if (strlen(currentTask->status) == 0) { // Check if the status is empty
                printf("Invalid Input! Status cannot be empty.\n");
                continue; // Skip the current iteration and retry input
            }
            if (!validateStatus(currentTask->status)) { // Validate the status value using the helper function
                printf("Invalid Input! Not a valid status.\n");
            }
        } while (!validateStatus(currentTask->status)); // Repeat the do-while loop until a valid status is entered

        printf("Task #%d addedd successfully!\n", currentTask->id); // Confirm that the task has been added successfully
        tasksAdded++; // Increment the count of successfully added tasks
    }

    *taskCount += newTaskCount; // Update the total count of tasks

    return tasksAdded; // Return the number of tasks added
}

//=================================================================================================================================================

/*
Function: To delete a task by its unique identifier (ID). 
Purpose: This function allows the user to delete a specific task by entering its ID, and shifts the remaining tasks in the array of tasks. 
Parameters: 
--> Task *taskArray: Pointer to the array of tasks. 
--> int taskCount: Total number of tasks in the array. 
Returns: 
--> int: The updated number of tasks after the deletion. 
IMPORTANT: 
--> If no tasks are available to delete, it informs the user and returns unchanged number of tasks. 
--> The function handles cases where the user input for ID does not point to an ID that exists. 
--> If the user enters '0', the operation cancels as there cannot be an ID below 1. 
*/
int deleteTaskById(Task *taskArray, int taskCount) {
    // Check if there are tasks available to delete
    if (taskCount == 0) {
        printf("No Tasks available to delete.\n");
        return taskCount; // Return unchanged task count as there are no tasks
    }

    int taskToDelete = -1; // Initialize variable to store task ID to delete
    while(1) {
        printf("\nEnter the ID of the task to delete (Enter '0' to return): ");

        char input[10]; // Buffer to store user input
        fgets(input, sizeof(input), stdin); // Read the ID input using fgets() to allow for consistency and validation

        // Parse formated input from a string to an integer into the location (&taskToDelete)
        if (sscanf(input, "%d", &taskToDelete) != 1 || taskToDelete < 0) {
            printf("Invalid Input! Please enter a valid numeric ID or 0 to return.\n");
            continue; // Skip the current iteration and retry input
        }

        // Handle '0' as a valid input to return to the menu
        if (taskToDelete == 0) {
            printf("User entered '0'! Returning to menu...\n");
            return taskCount; // Return unchanged task count as user entered '0'
        }

        break; // Exit the loop if valid input has been received
    }

    // Search for the task by its ID
    int indexFound = -1; // Initialize the indes of the task to delete
    for (int i = 0; i < taskCount; i++) {
        if (taskArray[i].id == taskToDelete) { // Compare user input for ID to the IDs found in the array of tasks
            indexFound = i; // Task found at this specific index
            break; // Exit the loop if a task with the ID has been found
        }
    }

    if (indexFound == -1) { // Task ID not found in the array as it remained '-1'
        printf("Task with ID %d not found.\n", taskToDelete);
        return taskCount; // Return unchanged task count as ID has not been found
    }

    // Shift the remaining tasks to fill the gap
    for (int i = indexFound; i < taskCount - 1; i++) {
        taskArray[i] = taskArray[i + 1]; // Move tasks to the left
    }

    printf("Task with ID %d deleted successfully.\n", taskToDelete);
    return (taskCount - 1); // Return the updated task Count
}

//=================================================================================================================================================

/*
Function: To modify a task by its unique identifier (ID). 
Purpose: This function allows the user to update the details of a specific task (title, description, due date, status). 
Parameters: 
--> Task *taskArray: Pointer to the array of tasks. 
--> int taskCount: Total number of tasks in the array. 
Returns: 
--> int: 1 if modifications were made, 0 otherwise.
IMPORTANT: 
--> If no tasks are available to modify, it informs the user and returns '0' to indicate that no modifications were made. 
--> The function tracks whether any fields were updated to determine if changes were saved.
*/

int modifyTaskById(Task *taskArray, int taskCount) {
    // Check if there are tasks available to modify
    if (taskCount == 0) {
        printf("No tasks available to modify.\n");
        return 0; // Return 0 as no modifications were made
    }

    int idOfTask = -1; // Initialize variable to store the task ID to modify
    while (1) {
        printf("\nPlease enter the ID of the task to modify (Enter '0' to return): ");

        char input[10]; // Buffer to store user input
        fgets(input, sizeof(input), stdin); // Read the ID input using fgets() to allow for consistency and validation

        // Parse formated input from a string to an integer into the location (&idOfTask)
        if (sscanf(input, "%d", &idOfTask) != 1 || idOfTask < 0) {
            printf("Invalid Input! Please enter a valid numeric ID or 0 to return.\n");
            continue; // Skip the current iteration and retry input
        }

        // Handle '0' as a valid input to return to the menu
        if (idOfTask == 0) {
            printf("User entered '0'! Returning to menu...\n");
            return 0; // Return 0 as no modifications were made
        }

        break; // Exit the loop if valid input has been received
    }

    // Find the task with the given ID
    Task *taskToModify = NULL; // Pointer to the task to be modified
    for (int i = 0; i < taskCount; i++) {
        if (taskArray[i].id == idOfTask) { // Compare user input for ID to the IDs found in the array of tasks
            taskToModify = &taskArray[i]; // Point to the matching task
            break; // Exit the loop if a task with the ID has been found
        }
    }

    if (taskToModify == NULL) { // Check if the task ID was not found
        printf("Task with ID %d not found.\n", idOfTask);
        return 0; // Return 0 as no modifications were made
    }

    printf("\n*** Modifying Task #%d ***\n", taskToModify->id);

    int modificationsMade = 0; // Flag to track if modifications were made

    // Modifying the title
    printf("Current title: %s\n", taskToModify->title);
    printf("Please enter new title (or press 'Enter' to continue): ");
    char newTitle[MAX_TITLE]; // Defining a temporary character array that holds the new task title
    fgets(newTitle, MAX_TITLE, stdin); // Read the title input using fgets() to include whitespace
    removeNewline(newTitle); // Remove the trailing character in title with the helper function
    if (strlen(newTitle) > 0) { // Check if the user entered a new title using the strlen() function
        strncpy(taskToModify->title, newTitle, MAX_TITLE); // Update the old title with the new one
        modificationsMade = 1; // Set modification flag
    }

    // Modifying Description
    printf("Current description: %s\n", taskToModify->description);
    printf("Please enter new description (or press 'Enter' to continue): ");
    char newDescription[MAX_DESCRIPTION]; // Defining a temporary character array that holds the new task description
    fgets(newDescription, MAX_DESCRIPTION, stdin); // Read the description input using fgets() to include whitespace
    removeNewline(newDescription); // Remove the trailing character in description with the helper function
    if (strlen(newDescription) > 0) { // Check if the user entered a new description using the strlen() function
        strncpy(taskToModify->description, newDescription, MAX_DESCRIPTION); // Update the old description with the new one
        modificationsMade = 1; //Set modification flag
    }

    // Modifying Due Date
    char newDueDate[MAX_DATE]; // Defining a temporary character array that holds the new task due date
    do {
        printf("Current due date: %s\n", taskToModify->dueDate);
        printf("Please enter new due date (YYYY-MM-DD) or press 'Enter' to continue: ");
        fgets(newDueDate, MAX_DATE, stdin); // Read the due date input using fgets() to allow for consistency and validation
        removeNewline(newDueDate); // Remove the trailing character in due date with the helper function
        if (strlen(newDueDate) == 0) { // Check if user entered nothing (except 'Enter') using the strlen() function
            break; // Exit the loop as no change was made
        }
        if (validateDueDate(newDueDate)) { // Validate the due date format YYYY-MM-DD using the helper function
            strncpy(taskToModify->dueDate, newDueDate, MAX_DATE); // Update the old due date with the new one
            modificationsMade = 1; // Set modification flag
            break; // Exit the loop if valid input has been received
        } else {
            printf("Invalid Input! Wrong date format.\n");
        } 
    } while (1);

    // Modifying Status
    char newStatus[MAX_STATUS]; // Defining a temporary character array that holds the new task status
    do {
        printf("Current status: %s\n", taskToModify->status);
        printf("Please enter new status (In Progress or Completed) or press 'Enter' to continue: ");
        while (getchar() != '\n'); // Clear the input buffer [NOTE: Caused issues but necessary]
        fgets(newStatus, MAX_STATUS, stdin); // Read the status input using fgets() to include whitespace
        removeNewline(newStatus); // Remove the trailing character in status with the helper function
        if (strlen(newStatus) == 0) { // Check if user entered nothing (except 'Enter') using the strlen() function
            break; // Exit the loop as no change was made
        }
        if (validateStatus(newStatus)) { // Validate the status value using the helper function
            if (strcmp(taskToModify->status, newStatus) != 0) { // Check if the value changed or remained the same
                strncpy(taskToModify->status, newStatus, MAX_STATUS); // Update the old status with the new one
                modificationsMade = 1; // Set modification flag
            }
            break; // Exit the loop if valid input has been received
        } else {
            printf("Invalid Input! Status must be 'In Progress' or 'Completed'.");
        }
    } while (1);

    if (modificationsMade) { // Check what output message should be displayed
        printf("Task #%d was updated successfully!\n", taskToModify->id);
    } else {
        printf("No changes were made to Task #%d.\n", taskToModify->id);
    }
    
    return modificationsMade; // Return whether modifications were made (1) or not (0)
}

//=================================================================================================================================================