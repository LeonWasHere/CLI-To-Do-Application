/*
PROG2007 
Individual Project - Winter 2025
Name: Leon Wasiliew (W0496661)
Date: 2025-04-08
Purpose: To write a header file that defines constants, data structures, and function prototypes.
*/

/* Inclusion guards */
#ifndef TASK_H
#define TASK_H

/* Header Files */
#include <stdio.h>  // Standard Library for input and output functions (e.g., printf, fgets, fprintf)
#include <stdlib.h> // Standard Library for memory management and utility functions (e.g., malloc, calloc, realloc, free)
#include <string.h> // Standard Library for string manipulation and functions (e.g., strcpy, strcmp, strcspn)
#include <ctype.h>  // Standard Library for character classification and manipulation (e.g., isdigit, tolower)
#include <time.h>   // Standard Library for date and time operations and functions (e.g., timestamps and date/time conversions)

/* Global Constants */
#define FILENAME "todo_list.txt" // File name used to save and load task data
#define MAX_TITLE 50          // Maximum length for the task titles
#define MAX_DESCRIPTION 100   // Maximum length for the task descriptions
#define MAX_DATE 11           // Maximum length for the task due dates (format: YYYY-MM-DD)
#define MAX_STATUS 25         // Maximum length for the task statuses (e.g., "In Progress" or "Completed")


/* Task Structure */
typedef struct {
    char title[MAX_TITLE];             // Stores the title of the task
    char description[MAX_DESCRIPTION]; // Stores the description of the task
    char dueDate[MAX_DATE];            // Stores the due date of the task in YYYY-MM-DD format
    char status[MAX_STATUS];           // Stores current status of the task (e.g., "In Progress" or "Completed")
    int id;                            // Stores the unique identifier (ID) of the task
} Task;


/* Function Prototypes/Declarations */
int addTask(Task **taskArray, int *taskCount);
void displayAllTasks(Task *taskArray, int taskCount);
int modifyTaskById(Task *taskArray, int taskCount);
int deleteTaskById(Task *taskArray, int taskCount);
void writeTasksToFile(Task *taskArray, int taskCount, const char *filename);
int loadTasksFromFile(Task **taskArray, const char *filename);

void removeNewline(char *charArray);
int validateDueDate(const char *dateLiteral);
int validateStatus(const char *status);

void displayTasksDueToday(Task *taskArray, int taskCount);
void displayOverdueTasks(Task *taskArray, int taskCount);

void getCurrentDate(char *dateString, int maxLength);

#endif /* TASK_H*/