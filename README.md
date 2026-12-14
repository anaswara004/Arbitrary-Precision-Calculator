# Arbitrary Precision Calculator (APC)

## Project Overview

The **Arbitrary Precision Calculator (APC)** is a command-line-based calculator developed using the C programming language to perform arithmetic operations on integers of arbitrary length.

In conventional C programming, built-in integer data types such as `int`, `long`, and `long long` have fixed storage capacities, which limit the size of numbers that can be represented. This project overcomes that limitation by representing each digit of a number as an individual node in a Doubly Linked List.

Instead of storing an entire number in a single variable, the calculator processes individual digits using linked list operations to perform arithmetic calculations.

The project supports four fundamental arithmetic operations: addition, subtraction, multiplication, and division. It also handles positive and negative operands by maintaining their signs separately from their numerical representation.

## Key Features

- Performs arithmetic operations on integers of arbitrary length.
- Implements addition, subtraction, multiplication, and division.
- Supports positive and negative integer operands.
- Uses Doubly Linked Lists to store individual digits.
- Handles carry propagation during addition and multiplication.
- Handles borrow propagation during subtraction.
- Implements multiplication using partial products.
- Implements division using repeated subtraction.
- Performs magnitude comparison before arithmetic operations.
- Removes unnecessary leading zeros from operands and results.
- Validates command-line arguments and numeric operands.
- Handles division-by-zero conditions.
- Uses dynamic memory allocation for linked list operations.

## Technologies Used

- **Programming Language:** C
- **Data Structure:** Doubly Linked List
- **Compiler:** GCC
- **Development Environment:** Linux / VS Code

## Data Structure Used

### Doubly Linked List (DLL)

A Doubly Linked List is used to represent large integers. Each node stores a single digit along with pointers to the previous and next nodes.

### Node Structure

```c
typedef struct node
{
    struct node *prev;
    int data;
    struct node *next;
} Dlist;
```

### Number Representation

For example, the number `12345` is represented as:

```text
HEAD                                      TAIL
  |                                         |
  v                                         v
 NULL <- [1] <-> [2] <-> [3] <-> [4] <-> [5] -> NULL
```

- The head points to the most significant digit.
- The tail points to the least significant digit.
- Each node stores one digit.
- The `prev` and `next` pointers allow traversal in both directions.

This representation allows the calculator to perform arithmetic operations without depending on the storage capacity of built-in integer data types.

## Project Structure

```text
APC/
│
├── main.c
│
├── addition.c
├── subtraction.c
├── multiplication.c
├── division.c
│
├── digit_to_list.c
├── list_operations.c
│
├── apc.h
├── Makefile
│
└── README.md
```

*The file names are illustrative. Update them to match the actual source files in your repository.*

### File Description

| File | Description |
|---|---|
| `main.c` | Validates command-line arguments, initializes linked lists, and invokes the appropriate arithmetic operation. |
| `addition.c` | Implements addition of large integers using carry handling and magnitude subtraction for operands with different signs. |
| `subtraction.c` | Implements subtraction using borrow handling and handles different operand signs. |
| `multiplication.c` | Implements multiplication using digit-by-digit multiplication and partial product accumulation. |
| `division.c` | Implements integer division using repeated subtraction. |
| `digit_to_list.c` | Converts command-line operands into Doubly Linked Lists and handles operand signs. |
| `list_operations.c` | Contains linked list utility functions such as insertion, deletion, comparison, and leading-zero removal. |
| `apc.h` | Contains structure definitions, macros, global variable declarations, and function prototypes. |
| `Makefile` | Automates compilation of the project. |

## Implementation Details

### 1. Operand Conversion – `digit_to_list()`

The command-line operands are received as strings and converted into Doubly Linked Lists before performing arithmetic operations.

The conversion process involves:

1. Identifying the sign of each operand.
2. Storing the sign separately using `sign1` and `sign2`.
3. Validating the operand to ensure that it contains only numeric digits after the optional sign.
4. Extracting individual digits from the input string.
5. Inserting each digit at the end of the linked list.
6. Removing unnecessary leading zeros.
7. Treating negative zero as positive zero.

For example:

```text
Input: -001234

Sign: -1

Linked List:
HEAD -> [1] <-> [2] <-> [3] <-> [4] <- TAIL
```

The sign is maintained separately, while the linked list stores only the magnitude.

### 2. Addition – `addition()`

Addition is implemented using digit-by-digit addition, starting from the least significant digit.

The implementation uses two functions:

- `addition()` – Handles signed addition.
- `add_abs()` – Performs addition of the absolute values of two operands.

**Algorithm:**

1. Check the signs of both operands.
2. If both operands have the same sign, perform magnitude addition.
3. If the signs differ, compare the magnitudes of the operands.
4. Subtract the smaller magnitude from the larger magnitude.
5. Determine the result sign based on the operand with the larger magnitude.
6. If both magnitudes are equal and signs differ, return zero.

**Magnitude Addition (`add_abs()`):**

1. Count the number of digits in both linked lists.
2. Insert leading zeros into the shorter list to make their lengths equal.
3. Start traversal from the tail of both lists.
4. Add corresponding digits along with the carry.
5. Calculate the result digit using modulo 10.
6. Calculate the carry using integer division by 10.
7. Insert each result digit at the beginning of the result list.
8. Insert the remaining carry, if any.
9. Remove unnecessary leading zeros.

**Example:**

```text
    123456789
  + 987654321
  -----------
   1111111110
```

### 3. Subtraction – `subtraction()`

Subtraction is implemented using digit-by-digit subtraction with borrow handling.

The implementation uses two functions:

- `subtraction()` – Handles signed subtraction.
- `sub_abs()` – Performs subtraction of absolute values.

**Algorithm:**

1. Check the signs of both operands.
2. If the signs differ, perform magnitude addition.
3. If the signs are the same, determine the result sign based on the operand magnitudes and the operand order.
4. Perform magnitude subtraction using the larger operand as the first operand.

**Magnitude Subtraction (`sub_abs()`):**

1. Start traversal from the tail of both linked lists.
2. Subtract the corresponding digits along with the borrow.
3. If the result is negative, add 10 to the current digit and set borrow to 1.
4. Insert the calculated digit at the beginning of the result list.
5. Continue until all digits of the larger operand are processed.
6. Remove unnecessary leading zeros.

**Example:**

```text
    987654321
  - 123456789
  -----------
    864197532
```

### 4. Multiplication – `multiplication()`

Multiplication is implemented using digit-by-digit multiplication and partial product accumulation.

The algorithm processes each digit of the second operand and multiplies it with every digit of the first operand.

**Algorithm:**

1. Initialize temporary linked lists to store partial products.
2. Traverse the second operand from right to left.
3. For each digit, traverse the first operand from right to left.
4. Multiply the corresponding digits and add the carry.
5. Calculate the result digit using modulo 10.
6. Calculate the carry using integer division by 10.
7. Insert zeros at the end of the partial product to maintain the correct positional value.
8. Add each partial product to the accumulated result using `add_abs()`.
9. Repeat until all digits of the second operand are processed.
10. Remove unnecessary leading zeros.

**Example:**

```text
       1234
     x  125
     ------
       6170
      24680
     123400
     ------
     154250
```

The sign of the multiplication result is determined by comparing the signs of the two operands. The result is negative when the operand signs differ.

### 5. Division – `division()`

Division is implemented using the repeated-subtraction approach, following the manual long-division method.

The algorithm processes the dividend one digit at a time and maintains a running remainder.

**Algorithm:**

1. Check whether the divisor is zero.
2. Initialize an empty remainder list.
3. Bring down the next digit from the dividend into the remainder.
4. Compare the current remainder with the divisor.
5. If the remainder is smaller than the divisor, insert zero into the quotient and bring down the next digit.
6. Otherwise, repeatedly subtract the divisor from the remainder.
7. Count the number of successful subtractions.
8. Insert the count as the next quotient digit.
9. Repeat until all digits of the dividend are processed.
10. Remove unnecessary leading zeros from the quotient.

The division operation produces an integer quotient. Any fractional portion is discarded.

**Example:**

```text
        102
      ______
12  |  1234
      -12
       ---
        03
        -0
        --
         34
        -24
         --
         10

Quotient = 102
```

The quotient sign is determined by comparing the signs of the operands. The quotient is negative when the operand signs differ.

## Sign Handling

The calculator maintains operand signs separately using global variables.

| Variable | Purpose |
|---|---|
| `sign1` | Stores the sign of the first operand. |
| `sign2` | Stores the sign of the second operand. |
| `flag` | Indicates whether the final result is negative. |

The sign of the result is determined according to the arithmetic operation.

| Operation | Sign handling |
|---|---|
| Addition | Depends on operand signs and magnitude comparison. |
| Subtraction | Depends on operand signs, magnitude comparison, and operand order. |
| Multiplication | Negative when operand signs differ. |
| Division | Negative when operand signs differ. |

Zero is always treated as a positive result.

## Compilation

Clone the repository:

```bash
git clone <your-repository-url>
```

Navigate to the project directory:

```bash
cd APC
```

Compile the project using the Makefile:

```bash
make
```

Alternatively, compile manually:

```bash
gcc *.c -o apc
```

## Execution

The calculator accepts two operands and an arithmetic operator through command-line arguments.

**Syntax:**

```bash
./apc operand1 operator operand2
```

### Addition

```bash
./apc 12345678901234567890 + 98765432109876543210
```

### Subtraction

```bash
./apc 98765432109876543210 - 12345678901234567890
```

### Multiplication

```bash
./apc 123456789 x 987654321
```

### Division

```bash
./apc 12341234567899876543212345678 / 123456787654
```

### Operations with Negative Numbers

```bash
./apc -500 + 200
./apc -500 - 200
./apc -50 x 20
./apc -100 / 5
```

**Note:** Use `x` as the multiplication operator. The implementation also accepts `*` in the operator validation, but `*` may be expanded by the shell unless quoted.

## Sample Test Cases

| Expression | Expected Result |
|---|---:|
| `12345 + 67890` | `80235` |
| `98765 - 12345` | `86420` |
| `123 x 45` | `5535` |
| `100 / 5` | `20` |
| `10 / 3` | `3` |
| `1234 / 12` | `102` |
| `-500 + 200` | `-300` |
| `-500 - 200` | `-700` |
| `-50 x 20` | `-1000` |
| `-100 / -5` | `20` |

## Error Handling

The project includes basic input validation and error handling for:

- Invalid number of command-line arguments.
- Invalid arithmetic operators.
- Non-numeric characters in operands.
- Missing digits after an optional positive or negative sign.
- Division by zero.
- Dynamic memory allocation failures.

## Concepts and Skills Applied

### C Programming
- Pointers and pointer manipulation
- Structures
- Dynamic memory allocation
- Functions and modular programming
- Command-line arguments
- String handling
- Global variables
- Memory management

### Data Structures
- Doubly Linked Lists
- Forward and backward traversal
- Node insertion and deletion
- Linked list comparison
- Dynamic data representation

### Algorithmic Concepts
- Digit-by-digit arithmetic
- Carry and borrow propagation
- Magnitude comparison
- Partial product accumulation
- Repeated-subtraction-based division
- Signed arithmetic handling

## Learning Outcomes

Through this project, I gained practical experience in:

- Implementing arithmetic operations on large integers using Doubly Linked Lists.
- Understanding dynamic memory allocation and pointer manipulation.
- Applying carry and borrow techniques to arithmetic operations.
- Developing multiplication using partial products.
- Implementing integer division using repeated subtraction.
- Handling signed operands and arithmetic edge cases.
- Organizing a C project into modular source and header files.
- Improving logical thinking and debugging skills.

## Future Enhancements

- Support for floating-point arithmetic.
- Optimization of multiplication and division algorithms.
- Improved memory cleanup and error recovery.
- Automated testing for arithmetic edge cases.
- Support for additional mathematical operations.

## Author

**Anaswara Jathish**

GitHub: [anaswara004](https://github.com/anaswara004)

---

**Project:** Arbitrary Precision Calculator (APC)  
**Language:** C  
**Data Structure:** Doubly Linked List  
**Application Type:** Command-Line Calculator