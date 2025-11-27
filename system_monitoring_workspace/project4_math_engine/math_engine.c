#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function pointer type for math operations
typedef float (*MathOperation)(float*, int);

// Math operations
float sum(float* data, int size) {
    float total = 0;
    for(int i = 0; i < size; i++) {
        total += data[i];
    }
    return total;
}

float average(float* data, int size) {
    if(size == 0) return 0;
    return sum(data, size) / size;
}

float maximum(float* data, int size) {
    if(size == 0) return 0;
    float max = data[0];
    for(int i = 1; i < size; i++) {
        if(data[i] > max) max = data[i];
    }
    return max;
}

float minimum(float* data, int size) {
    if(size == 0) return 0;
    float min = data[0];
    for(int i = 1; i < size; i++) {
        if(data[i] < min) min = data[i];
    }
    return min;
}

// Bubble sort implementation
void sortArray(float* data, int size, int ascending) {
    for(int i = 0; i < size - 1; i++) {
        for(int j = 0; j < size - i - 1; j++) {
            if((ascending && data[j] > data[j + 1]) || 
               (!ascending && data[j] < data[j + 1])) {
                // Swap
                float temp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = temp;
            }
        }
    }
}

void displayData(float* data, int size) {
    if(size == 0) {
        printf("No data available.\n");
        return;
    }
    
    printf("Current dataset [");
    for(int i = 0; i < size; i++) {
        printf("%.2f", data[i]);
        if(i < size - 1) printf(", ");
    }
    printf("]\n");
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main() {
    printf("=========================================\n");
    printf("    MATH DATA PROCESSING ENGINE (C)\n");
    printf("=========================================\n");
    printf(" Using Function Pointers & Dynamic Memory\n\n");
    
    float* data = NULL;
    int size = 0;
    int capacity = 0;
    
    // Array of function pointers
    MathOperation operations[] = {sum, average, maximum, minimum};
    char* operationNames[] = {"Sum", "Average", "Maximum", "Minimum"};
    int numOperations = 4;
    
    int choice;
    do {
        printf("\n MATH ENGINE MENU\n");
        printf("1.  Enter/Modify Data\n");
        printf("2.  View Current Data\n");
        printf("3.  Calculate Sum\n");
        printf("4.  Calculate Average\n");
        printf("5.  Find Maximum\n");
        printf("6.  Find Minimum\n");
        printf("7.  Sort Data (Ascending)\n");
        printf("8.  Sort Data (Descending)\n");
        printf("9.  Run All Operations\n");
        printf("10. Exit\n");
        printf("Choose an option (1-10): ");
        
        if(scanf("%d", &choice) != 1) {
            printf(" Invalid input! Please enter a number.\n");
            clearInputBuffer();
            continue;
        }
        
        switch(choice) {
            case 1: {
                // Dynamic data input
                printf("How many numbers? ");
                int newSize;
                if(scanf("%d", &newSize) != 1 || newSize < 0) {
                    printf(" Invalid size! Please enter a positive number.\n");
                    clearInputBuffer();
                    break;
                }
                
                if(newSize > capacity) {
                    // Reallocate memory if needed
                    float* newData = (float*)realloc(data, newSize * sizeof(float));
                    if(newData == NULL) {
                        printf(" Memory allocation failed!\n");
                        break;
                    }
                    data = newData;
                    capacity = newSize;
                }
                
                size = newSize;
                if(size > 0) {
                    printf("Enter %d numbers (separated by spaces):\n", size);
                    for(int i = 0; i < size; i++) {
                        if(scanf("%f", &data[i]) != 1) {
                            printf(" Invalid number! Please enter numeric values.\n");
                            clearInputBuffer();
                            size = 0; // Reset size on error
                            break;
                        }
                    }
                    printf(" Data entered successfully!\n");
                } else {
                    printf(" Data cleared.\n");
                }
                break;
            }
            
            case 2:
                displayData(data, size);
                break;
                
            case 3:
            case 4:
            case 5:
            case 6: {
                if(size > 0) {
                    int opIndex = choice - 3;
                    float result = operations[opIndex](data, size);
                    printf("🔹 %s: %.2f\n", operationNames[opIndex], result);
                } else {
                    printf(" No data available. Please enter data first.\n");
                }
                break;
            }
            
            case 7:
                if(size > 0) {
                    sortArray(data, size, 1);
                    printf(" Data sorted in ascending order.\n");
                    displayData(data, size);
                } else {
                    printf(" No data available.\n");
                }
                break;
                
            case 8:
                if(size > 0) {
                    sortArray(data, size, 0);
                    printf(" Data sorted in descending order.\n");
                    displayData(data, size);
                } else {
                    printf(" No data available.\n");
                }
                break;
                
            case 9:
                if(size > 0) {
                    printf("\n=== ALL OPERATIONS ===\n");
                    for(int i = 0; i < numOperations; i++) {
                        float result = operations[i](data, size);
                        printf("🔹 %s: %.2f\n", operationNames[i], result);
                    }
                    
                    // Show sorted versions
                    printf("\n=== SORTED DATA ===\n");
                    
                    // Ascending
                    float* temp = (float*)malloc(size * sizeof(float));
                    if(temp) {
                        memcpy(temp, data, size * sizeof(float));
                        sortArray(temp, size, 1);
                        printf("Ascending: [");
                        for(int i = 0; i < size; i++) {
                            printf("%.2f", temp[i]);
                            if(i < size - 1) printf(", ");
                        }
                        printf("]\n");
                        
                        // Descending
                        sortArray(temp, size, 0);
                        printf("Descending: [");
                        for(int i = 0; i < size; i++) {
                            printf("%.2f", temp[i]);
                            if(i < size - 1) printf(", ");
                        }
                        printf("]\n");
                        
                        free(temp);
                    }
                } else {
                    printf(" No data available. Please enter data first.\n");
                }
                break;
                
            case 10:
                printf("Exiting Math Engine. Goodbye! \n");
                break;
                
            default:
                printf(" Invalid choice! Please try again.\n");
        }
        
        clearInputBuffer(); // Clear any leftover input
    } while(choice != 10);
    
    // Free dynamically allocated memory
    free(data);
    
    return 0;
}



