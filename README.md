# Matrix

Matrix is a custom C library that provides a set of fundamental operations for working with numerical matrices.

The project focuses on implementing core linear algebra functionality with careful memory management and numerical accuracy.

---

## 📌 About the Project

This library implements a matrix data structure and a collection of operations commonly used in mathematical computations, scientific applications, and computer graphics.

The implementation emphasizes:
- correct handling of matrix dimensions,
- numerical stability,
- clean and maintainable C code,
- explicit memory management.

All core operations are covered by unit tests.

---

## ✨ Features

- Dynamic matrix creation and destruction
- Matrix comparison with floating-point tolerance
- Matrix addition and subtraction
- Matrix multiplication (matrix–matrix and matrix–scalar)
- Matrix transpose
- Determinant calculation
- Matrix of algebraic complements
- Inverse matrix computation
- Unit-tested functionality

---

## 🛠 Technologies

- **C (C11)**
- **GCC**
- **Make**
- **Check** (unit testing)
- **gcov** (code coverage)

---

## 📂 Project Structure

```
src/        # Matrix library implementation
unit_test/ # Unit tests
```

---

## 🔧 Matrix Representation

Each matrix is represented as a structure containing:
- a dynamically allocated 2D array of `double` values,
- the number of rows,
- the number of columns.

This design allows flexible handling of matrices of arbitrary size.

---

## ➕ Supported Operations

### Basic Operations
- Create and remove matrices
- Compare matrices with precision up to 6 decimal places
- Add and subtract matrices
- Multiply matrices and scalars

### Advanced Operations
- Transpose
- Determinant calculation
- Matrix of algebraic complements
- Inverse matrix computation

All operations validate input dimensions and return explicit error codes.

---

## 🧪 Testing

- Unit tests verify correctness of all matrix operations
- Edge cases and invalid inputs are handled explicitly
- Code coverage is measured using `gcov`

---

## 🎯 Project Goals

- Practice implementation of linear algebra algorithms in C
- Improve understanding of dynamic memory management
- Write reliable and testable numerical code
- Build reusable low-level libraries

---

## 🚀 Build & Run

```bash
make
make test
```

---

## 📎 Notes

This project is intended for educational and demonstrational purposes and is suitable for showcasing low-level C programming and numerical computation skills.