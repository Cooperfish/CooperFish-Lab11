#ifndef MATRIX_H
#define MATRIX_H

#include <iostream>
#include <iomanip>
#include <memory>
#include <stdexcept>
#include <string>

template <typename T = int>
class Matrix {
private:
    int n_;
    std::unique_ptr<T[]> data_;

    void check_index(int r, int c) const {
        if (r < 0 || r >= n_ || c < 0 || c >= n_) {
            throw std::out_of_range("Index out of bounds");
        }
    }

public:
    // Default constructor
    Matrix() : n_(0), data_(nullptr) {}

    // Size constructor
    explicit Matrix(int n) : n_(n), data_(std::make_unique<T[]>(n * n)) {}

    // Copy constructor (deep copy)
    Matrix(const Matrix& other) : n_(other.n_), data_(std::make_unique<T[]>(other.n_ * other.n_)) {
        for (int i = 0; i < n_ * n_; ++i) {
            data_[i] = other.data_[i];
        }
    }

    // Copy assignment (deep copy)
    Matrix& operator=(const Matrix& other) {
        if (this == &other) return *this;
        n_ = other.n_;
        data_ = std::make_unique<T[]>(n_ * n_);
        for (int i = 0; i < n_ * n_; ++i) {
            data_[i] = other.data_[i];
        }
        return *this;
    }

    // Move constructor
    Matrix(Matrix&& other) noexcept = default;

    // Move assignment
    Matrix& operator=(Matrix&& other) noexcept = default;

    // Size accessor
    int size() const { return n_; }

    // Element access
    T get(int r, int c) const {
        check_index(r, c);
        return data_[r * n_ + c];
    }

    void set(int r, int c, const T& value) {
        check_index(r, c);
        data_[r * n_ + c] = value;
    }

    // Read matrix
    void read(std::istream& in) {
        if (n_ <= 0) throw std::logic_error("Matrix size must be set before reading data");
        for (int r = 0; r < n_; ++r) {
            for (int c = 0; c < n_; ++c) {
                T v;
                if (!(in >> v)) throw std::runtime_error("Failed to read matrix data");
                set(r, c, v);
            }
        }
    }

    // Display
    void display(std::ostream& out = std::cout, int width = 4) const {
        for (int r = 0; r < n_; ++r) {
            for (int c = 0; c < n_; ++c) {
                out << std::setw(width) << get(r, c);
                if (c + 1 < n_) out << ' ';
            }
            out << '\n';
        }
    }

    // Operator+: addition
    Matrix operator+(const Matrix& other) const {
        if (n_ != other.n_) throw std::invalid_argument("Matrix sizes must match for addition");
        Matrix result(n_);
        for (int i = 0; i < n_ * n_; ++i) {
            result.data_[i] = data_[i] + other.data_[i];
        }
        return result;
    }

    // Operator*: multiplication
    Matrix operator*(const Matrix& other) const {
        if (n_ != other.n_) throw std::invalid_argument("Matrix sizes must match for multiplication");
        Matrix result(n_);
        for (int r = 0; r < n_; ++r) {
            for (int c = 0; c < n_; ++c) {
                T sum = T{};
                for (int k = 0; k < n_; ++k) {
                    sum += get(r, k) * other.get(k, c);
                }
                result.set(r, c, sum);
            }
        }
        return result;
    }

    // Diagonal sum
    T diagonal_sum() const {
        T sum = T{};
        for (int i = 0; i < n_; ++i) {
            sum += get(i, i);
            sum += get(i, n_ - 1 - i);
        }
        return sum;
    }

    // Swap rows
    Matrix swap_rows(int r1 = 0, int r2 = 1) const {
        if (r1 < 0 || r1 >= n_ || r2 < 0 || r2 >= n_) throw std::out_of_range("Row indices out of bounds");
        Matrix result(*this); // deep copy
        for (int c = 0; c < n_; ++c) {
            std::swap(result.data_[r1 * n_ + c], result.data_[r2 * n_ + c]);
        }
        return result;
    }

    // Swap cols
    Matrix swap_cols(int c1 = 0, int c2 = 1) const {
        if (c1 < 0 || c1 >= n_ || c2 < 0 || c2 >= n_) throw std::out_of_range("Column indices out of bounds");
        Matrix result(*this); // deep copy
        for (int r = 0; r < n_; ++r) {
            std::swap(result.data_[r * n_ + c1], result.data_[r * n_ + c2]);
        }
        return result;
    }

    // Update element
    void update(int row = 0, int col = 0, const T& value = static_cast<T>(100)) {
        set(row, col, value);
    }
};

#endif
