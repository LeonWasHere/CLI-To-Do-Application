/*
PROG2007 
Individual Project - Winter 2025
Name: Leon Wasiliew (W0496661)
Date: 2025-04-08
Purpose: To write a file containing utility functions. 
- Removing newline characters
- Formatting dates
- Validating date and status
*/

// #include <stdio.h>  // Standard Library for input and output functions (e.g., printf, fgets, fprintf)
// #include <stdlib.h> // Standard Library for memory management and utility functions (e.g., malloc, calloc, realloc, free)
// #include <string.h> // Standard Library for string manipulation and functions (e.g., strcpy, strcmp, strcspn)
// #include <ctype.h>  // Standard Library for character classification and manipulation (e.g., isdigit, tolower)
// #include <time.h>   // Standard Library for date and time operations and functions (e.g., timestamps and date/time conversions)
#include "task.h" // User-Defined Header File for constants, "Task" data structure, and function prototypes for the To-Do List

//=================================================================================================================================================

/*
Function: To remove the newline character from the end of a string input.
Purpose: This function ensures the string input is clean by removing the trailing newline character (\n).
*/
void removeNewline(char *charArray) {
    int length = strlen(charArray); // Get the length of the input string
    if (length > 0 && charArray[length -1] == '\n') { // Check if the last character is a newline characterc (\n)
        charArray[length - 1] = '\0'; // Replace the newline character (\n) with the null terminator (\0)
    }
}

//=================================================================================================================================================

/*
Function: To validate if the date literal is in the format YYYY-MM-DD (e.g., "2025-04-09").
Purpose: This function ensures that the input string matches the expected date format, which is key for the date functionality of tasks.
Parameters:
--> const char *dateLiteral: The input string to validate.
Returns:
--> 1 (Valid Date): If the input is of the specified format YYYY-MM-DD.
--> 0 (Invalid Date): If the input is NOT of the specified format.
*/
int validateDueDate(const char *dateLiteral) {
    if (strlen(dateLiteral) != 10) { // Check if the string is exactly 10 characters long
        return 0; // Return 0 as the length does not match the format
    }
    if (dateLiteral[4] != '-' || dateLiteral[7] != '-') { // Check if the dashes are in the right position
        return 0; // Return 0 as the dash placement is incorrect
    }
    // Check if all other characters besides the dashes are digits
    for (int i = 0; i < 10; i++) { // Loop through each character in the string
        if (i == 4 || i == 7 ) { // Skip the dash position
            continue;
        }
        if (!isdigit(dateLiteral[i])) { // Check if the character is a digit (0-9)
            return 0; // Return 0 as non-digit character is found
        }
    }

    return 1; // Return 1 as the input matches the valid date format
}

//=================================================================================================================================================

/*
Function: To check if the status is either "In Progress" or "Completed".
Purpose: This function ensures that the input matches one of the valid predefined values.
Parameters:
--> const char *status: The input string to validate.
Returns:
--> 1 (Valid Status): If the input matches "In Progress" or "Completed".
--> 0 (Invalid Status): If the input does NOT match either valid status.
*/
int validateStatus(const char *status) {
    // Use strcmp (string compare) to compare the input with the valid status values
    return (strcmp(status, "In Progress") == 0 || strcmp (status, "Completed") == 0); // Return 1 as the input matches one of the values
}

//=================================================================================================================================================

/*
Function: To retrieve the current date and format it as a string (YYYY-MM-DD)'
Purpose: This function provides a way to retrieve today's date, and filter tasks due today or overdue tasks.
Parameters:
--> char *dateString: The buffer to store the formatted date.
--> int maxLength: The maximum length of the buffer to ensure safety.
*/
void getCurrentDate(char *dateString, int maxLength) {
    time_t currentTime = time(NULL); // Get the current time (seconds)
    struct tm *today = localtime(&currentTime); // Convert the time to local date/time
    strftime(dateString, maxLength, "%Y-%m-%d", today); // Format the data as YYYY-MM-DD and store it in the buffer
}

//=================================================================================================================================================