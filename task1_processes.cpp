#include <unistd.h>
#include <sys/wait.h>
#include <stdio.h>
#include <stdlib.h>
#include "Matrix.h"
#include "task1_printstatus.cpp"

void task1_processes(const char* matrixFile1, const char* matrixFile2) {
    // Load matrices
    Matrix m1, m2;
    if (!m1.loadFromFile(matrixFile1) || !m2.loadFromFile(matrixFile2)) {
        printf("Error: Failed to load one or both matrices\n");
        return;
    }

    // Verify matrices are square and compatible
    int size1 = m1.getSize();
    int size2 = m2.getSize();
    if (size1 != size2 || size1 <= 0) {
        printf("Error: Matrices must be square and of the same size for multiplication\n");
        return;
    }

    // Create result matrix
    Matrix result(size1);

    // Start process-based matrix multiplication
    printf("=== TASK 1.1: PROCESS-BASED MATRIX MULTIPLICATION ===\n");
    printf("Starting process-based matrix multiplication:\n");

    pid_t pid;
    for (int i = 0; i < size1; i++) {
        pid = fork();
        if (pid == 0) { // Child process
            process_printStatus(getpid(), i, 0);
            result.matrixCalculator(m1, m2, i);
            process_printStatus(getpid(), i, 1);

            // Write result row to temporary file
            char tempFile[20];
            snprintf(tempFile, sizeof(tempFile), "temp_row_%d.txt", i);
            FILE* temp = fopen(tempFile, "w");
            for (int j = 0; j < size1; j++) {
                fprintf(temp, "%d ", result.getElement(i, j));
            }
            fclose(temp);
            exit(0);
        } else if (pid < 0) {
            printf("Fork failed\n");
            return;
        }
    }

    // Parent process waits for all children
    for (int i = 0; i < size1; i++) {
        wait(NULL);
    }

    // Read temporary files and assemble result
    for (int i = 0; i < size1; i++) {
        char tempFile[20];
        snprintf(tempFile, sizeof(tempFile), "temp_row_%d.txt", i);
        FILE* temp = fopen(tempFile, "r");
        if (temp) {
            int value;
            for (int j = 0; j < size1; j++) {
                fscanf(temp, "%d", &value);
                result.setElement(i, j, value);
            }
            fclose(temp);
            remove(tempFile); // Delete temporary file
        }
    }

    // Print result
    printf("Resulting Matrix (Process-based) size: %dx%d\n", size1, size1);
    result.print();
}