#include <thread>
#include <mutex>
#include <stdio.h>
#include "Matrix.h"
#include "task1_printstatus.cpp"

std::mutex mtx;

void workerThread(const Matrix& m1, const Matrix& m2, Matrix& result, int rowIndex) {
    thread_printStatus(std::this_thread::get_id(), rowIndex, 0);
    result.matrixCalculator(m1, m2, rowIndex);
    thread_printStatus(std::this_thread::get_id(), rowIndex, 1);
}

void task1_threads(const char* matrixFile1, const char* matrixFile2) {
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

    // Start thread-based matrix multiplication
    printf("=== TASK 1.2: THREAD-BASED MATRIX MULTIPLICATION ===\n");
    printf("Starting thread-based matrix multiplication:\n");

    // Create and start worker threads
    std::thread threads[size1];
    for (int i = 0; i < size1; i++) {
        threads[i] = std::thread(workerThread, std::ref(m1), std::ref(m2), std::ref(result), i);
    }

    // Wait for all threads to complete
    for (int i = 0; i < size1; i++) {
        threads[i].join();
    }

    // Print result
    printf("Resulting Matrix (Thread-based) size: %dx%d\n", size1, size1);
    result.print();
}