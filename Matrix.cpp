#include "Matrix.h"
#include <fstream>
#include <sstream>
#include <string>
#include <iostream>

// If you wish to include any helper functions, please do so at the end of this file.

/*=================================================================================*/
// Default Constructor
Matrix::Matrix() : size(0), data(NULL) {
}

Matrix::Matrix(int matrixSize) : size(matrixSize), data(NULL) {
    if (size > 0) {
        data = new int*[size];
        for (int i = 0; i < size; i++) {
            data[i] = new int[size];
            for (int j = 0; j < size; j++) {
                data[i][j] = 0;
            }
        }
    }
}

// Copy Constructor
Matrix::Matrix(const Matrix& other) : size(other.size), data(NULL) {
    if (size > 0) {
        data = new int*[size];
        for (int i = 0; i < size; i++) {
            data[i] = new int[size];
            for (int j = 0; j < size; j++) {
                data[i][j] = other.data[i][j];
            }
        }
    }
}

// Assignment operator
Matrix& Matrix::operator=(const Matrix& other) {
    if (this != &other) {
        // Clean up existing data
        if (data != NULL) {
            for (int i = 0; i < size; i++) {
                delete[] data[i];
            }
            delete[] data;
        }
        
        // Copy size and allocate new memory
        size = other.size;
        if (size > 0) {
            data = new int*[size];
            for (int i = 0; i < size; i++) {
                data[i] = new int[size];
                for (int j = 0; j < size; j++) {
                    data[i][j] = other.data[i][j];
                }
            }
        }
    }
    return *this;
}

// Destructor
Matrix::~Matrix() {
    if (data != NULL) {
        for (int i = 0; i < size; i++) {
            delete[] data[i];
        }
        delete[] data;
    }
}

/*=================================================================================*/

// Get the size of the matrix
int Matrix::getSize() const {
    return size;
}

// Load matrix from file
bool Matrix::loadFromFile(const char* filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filename << std::endl;
        return false;
    }

    // Clean up existing data
    if (data != NULL) {
        for (int i = 0; i < size; i++) {
            delete[] data[i];
        }
        delete[] data;
        data = NULL;
        size = 0;
    }

    // Read file to determine size and validate
    std::vector<std::vector<int>> tempData;
    std::string line;
    int rowCount = 0;
    int colCount = -1;

    while (std::getline(file, line)) {
        // Skip empty lines
        if (line.empty()) continue;

        std::istringstream iss(line);
        std::vector<int> row;
        int value;
        while (iss >> value) {
            row.push_back(value);
        }

        // Check if row is empty after parsing
        if (row.empty()) continue;

        // Validate column count
        if (colCount == -1) {
            colCount = row.size();
        } else if (row.size() != colCount) {
            std::cerr << "Error: Matrix is not square or has inconsistent columns" << std::endl;
            file.close();
            return false;
        }

        tempData.push_back(row);
        rowCount++;
    }

    file.close();

    // Check if matrix is square
    if (rowCount != colCount) {
        std::cerr << "Error: Matrix is not square" << std::endl;
        return false;
    }

    // Allocate memory and copy data
    size = rowCount;
    if (size > 0) {
        data = new int*[size];
        for (int i = 0; i < size; i++) {
            data[i] = new int[size];
            for (int j = 0; j < size; j++) {
                data[i][j] = tempData[i][j];
            }
        }
    }

    return true;
}

// Get element at position (row, col)
int Matrix::getElement(int row, int col) const {
    if (data == NULL || row < 0 || row >= size || col < 0 || col >= size) {
        return 0;
    }
    return data[row][col];
}

// Set element at position (row, col)
void Matrix::setElement(int row, int col, int value) {
    if (data != NULL && row >= 0 && row < size && col >= 0 && col < size) {
        data[row][col] = value;
    }
}

// Main matrix multiplication function
void Matrix::matrixCalculator(const Matrix& matrix1, const Matrix& matrix2, int rowIndex) {
    if (rowIndex < 0 || rowIndex >= size || matrix1.getSize() != matrix2.getSize() || matrix1.getSize() != size) {
        return;
    }

    for (int j = 0; j < size; j++) {
        int sum = 0;
        for (int k = 0; k < size; k++) {
            sum += matrix1.getElement(rowIndex, k) * matrix2.getElement(k, j);
        }
        setElement(rowIndex, j, sum);
    }
}

// Thread worker function for thread function
void threadWorker(const Matrix& matrix1, const Matrix& matrix2, Matrix& result, int rowIndex, std::mutex* printMutex) {
    {
        std::lock_guard<std::mutex> lock(*printMutex);
        std::cout << "Thread for row " << rowIndex << " started" << std::endl;
    }

    result.matrixCalculator(matrix1, matrix2, rowIndex);

    {
        std::lock_guard<std::mutex> lock(*printMutex);
        std::cout << "Thread for row " << rowIndex << " completed" << std::endl;
    }
}