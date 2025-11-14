// main.cpp
#include <iostream>
#include <fstream>
#include <string>
#include "Matrix.h"

int main() {
    std::string filename;
    std::cout << "Enter the input file name: ";
    std::cin >> filename;

    std::ifstream fin(filename);
    if (!fin) {
        std::cerr << "Error: cannot open file '" << filename << "'\n";
        return 1;
    }

    int N;
    if (!(fin >> N) || N <= 0) {
        std::cerr << "Error: invalid matrix size\n";
        return 1;
    }

    Matrix<int> A(N), B(N);
    A.read(fin);
    B.read(fin);

    int choice;
    do {
        std::cout << "\nChoose an operation:\n";
        std::cout << "1. Display a matrix\n";
        std::cout << "2. Add matrices (A + B)\n";
        std::cout << "3. Multiply matrices (A * B)\n";
        std::cout << "4. Diagonal sum\n";
        std::cout << "5. Swap rows\n";
        std::cout << "6. Swap columns\n";
        std::cout << "7. Update element\n";
        std::cout << "0. Exit\n";
        std::cout << "Enter choice: ";
        std::cin >> choice;

        auto pickMatrix = [&](const std::string& action) -> Matrix<int>* {
            char which;
            std::cout << "Choose matrix for " << action << " (A/B): ";
            std::cin >> which;
            if (which == 'A' || which == 'a') return &A;
            if (which == 'B' || which == 'b') return &B;
            std::cout << "Invalid choice, defaulting to A.\n";
            return &A;
        };

        switch (choice) {
            case 1: {
                Matrix<int>* M = pickMatrix("display");
                M->display();
                break;
            }
            case 2: {
                Matrix<int> C = A + B;
                std::cout << "\nA + B:\n"; C.display();
                break;
            }
            case 3: {
                Matrix<int> D = A * B;
                std::cout << "\nA * B:\n"; D.display();
                break;
            }
            case 4: {
                Matrix<int>* M = pickMatrix("diagonal sum");
                std::cout << "\nDiagonal sum: " << M->diagonal_sum() << "\n";
                break;
            }
            case 5: {
                Matrix<int>* M = pickMatrix("row swap");
                int r1, r2;
                std::cout << "Enter two row indices to swap: ";
                std::cin >> r1 >> r2;
                Matrix<int> swapped = M->swap_rows(r1, r2);
                swapped.display();
                break;
            }
            case 6: {
                Matrix<int>* M = pickMatrix("column swap");
                int c1, c2;
                std::cout << "Enter two column indices to swap: ";
                std::cin >> c1 >> c2;
                Matrix<int> swapped = M->swap_cols(c1, c2);
                swapped.display();
                break;
            }
            case 7: {
                Matrix<int>* M = pickMatrix("update");
                int r, c, val;
                std::cout << "Enter row, column, and new value: ";
                std::cin >> r >> c >> val;
                Matrix<int> updated = *M;
                updated.update(r, c, val);
                updated.display();
                break;
            }
            case 0:
                std::cout << "Exiting...\n";
                break;
            default:
                std::cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    return 0;
}
