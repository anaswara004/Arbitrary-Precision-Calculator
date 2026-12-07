# Arbitrary Precision Calculator (APC)

## Project Overview

The **Arbitrary Precision Calculator (APC)** is a command-line calculator developed using the C programming language to perform arithmetic operations on integers of arbitrary length.

Unlike conventional arithmetic operations that are limited by the storage capacity of built-in data types such as `int` and `long`, this project handles large numbers by representing each digit as an individual node in a **Doubly Linked List**.

The calculator performs addition, subtraction, multiplication, and division using digit-by-digit arithmetic operations. Dynamic memory allocation is used to create and manage linked list nodes based on the size of the input numbers.

## Features

- **Addition (+):** Performs addition of large integers using carry propagation.
- **Subtraction (-):** Performs subtraction using borrowing and handles negative results.
- **Multiplication (*):** Performs multiplication of large integers.
- **Division (/):** Performs integer division to obtain the quotient.
- **Arbitrary-Length Input:** Supports integers larger than the range of standard C data types, subject to available memory.
- **Dynamic Memory Allocation:** Allocates memory for linked list nodes based on the number of digits.
- **Command-Line Interface:** Accepts operands and operators through command-line arguments.
- **Input Validation:** Validates command-line arguments, operators, and numeric operands.

## Technologies and Concepts Used

| Category | Technologies / Concepts |
|---|---|
| Programming Language | C |
| Data Structure | Doubly Linked List |
| Memory Management | Dynamic Memory Allocation (`malloc`, `free`) |
| Pointer Concepts | Pointers and Double Pointers |
| Arithmetic Logic | Carry and Borrow Operations |
| Input Handling | Command-Line Arguments |
| File Organization | Header Files and Modular Programming |
| Build Tool | Makefile |
| Compiler | GCC |

## Project Structure

```text
Arbitrary-Precision-Calculator/
│
├── main.c
├── addition.c
├── subtraction.c
├── multiplication.c
├── division.c
├── digit_to_list.c
├── list_operations.c
├── apc.h
├── Makefile
├── README.md
└── .gitignore
```

*Note: The file names shown above are illustrative. Refer to the actual project files for the exact structure.*

## Working Principle

The calculator uses a **Doubly Linked List** to represent large integers.

Each node stores a single digit of the input number. The digits are stored in their original order, with the most significant digit at the head and the least significant digit at the tail.

For example, the number `12345` is represented as:

```text
HEAD
  |
  v
+---+    +---+    +---+    +---+    +---+
| 1 |<-->| 2 |<-->| 3 |<-->| 4 |<-->| 5 |
+---+    +---+    +---+    +---+    +---+
                                       |
                                      TAIL
```

Each node contains:

- `data` – Stores an individual digit.
- `prev` – Points to the previous node.
- `next` – Points to the next node.

The head and tail pointers allow traversal in both directions, making it convenient to perform arithmetic operations from the least significant digit.

## Arithmetic Operations

### 1. Addition

Addition is performed by traversing both linked lists from tail to head.

**Algorithm:**

1. Count the number of digits in both operands.
2. Equalize their lengths by inserting zeros at the beginning of the shorter number.
3. Start addition from the least significant digits.
4. Add corresponding digits along with the carry from the previous operation.
5. Store the last digit of the sum in the result list.
6. Calculate the carry for the next position.
7. Insert the remaining carry, if any.
8. Remove leading zeros from the result.

**Example:**

```text
   98765
 + 12345
 -------
  111110
```

### 2. Subtraction

Subtraction is performed using the borrowing method.

**Algorithm:**

1. Compare the two operands to determine the larger number.
2. Use the larger operand as the first operand when necessary.
3. Equalize the number of digits by inserting zeros at the beginning.
4. Start subtraction from the least significant digits.
5. Reduce the current digit by one if there is a previous borrow.
6. If the current digit is smaller than the corresponding digit in the second operand, add 10 and set the borrow.
7. Insert each resulting digit at the beginning of the result list.
8. Remove leading zeros.
9. Set the negative sign when the original second operand is larger.

**Example:**

```text
   54321
 - 12345
 -------
   41976
```

### 3. Multiplication

Multiplication is performed using digit-by-digit multiplication with carry handling.

**Algorithm:**

1. Traverse the operands from right to left.
2. Multiply the digits and add the carry.
3. Store the resulting digits in the result list.
4. Update the carry for subsequent positions.
5. Combine the partial products to obtain the final result.

**Example:**

```text
    1234
  x   12
  ------
    2468
   12340
  ------
   14808
```

### 4. Division

Division is implemented using integer division logic to obtain the quotient.

**Algorithm:**

1. Check whether the divisor is zero.
2. Compare the dividend and divisor.
3. Process the dividend digits to calculate the quotient.
4. Perform subtraction and comparison as required by the division algorithm.
5. Store the quotient digits in the result list.
6. Remove leading zeros from the quotient.

**Example:**

```text
123456 / 123 = 1003
```

Division produces an integer quotient. The remainder is not displayed unless separately implemented.

## Compilation

The project uses a **Makefile** to simplify the compilation process.

Open the terminal inside the project directory and execute:

```bash
make
```

This compiles the source files and generates the executable.

To remove generated object files and the executable, run:

```bash
make clean
```

*Note: The `make clean` command depends on the clean target being defined in the Makefile.*

## Execution

The calculator accepts three command-line arguments:

**Syntax:**

```bash
./apc <operand1> <operator> <operand2>
```

**Examples:**

**Addition**

```bash
./apc 123456 + 789012
```

**Subtraction**

```bash
./apc 987654 - 123456
```

**Multiplication**

```bash
./apc 1234 '*' 12
```

**Division**

```bash
./apc 123456 / 123
```

*Note: Quoting `*` prevents the shell from interpreting it as a wildcard.*

## Sample Outputs

```text
$ ./apc 123456 + 789012

Head -> 9 -> 1 -> 2 -> 4 -> 6 -> 8 -> Tail

$ ./apc 987654 - 123456

Head -> 8 -> 6 -> 4 -> 1 -> 9 -> 8 -> Tail

$ ./apc 1234 '*' 12

Head -> 1 -> 4 -> 8 -> 0 -> 8 -> Tail

$ ./apc 123456 / 123

Head -> 1 -> 0 -> 0 -> 3 -> Tail
```

*The sample outputs illustrate the result digits in linked-list order. Adjust the formatting to match the actual output of your `print_list()` function.*

## Error Handling

The project includes checks for common input and execution errors:

- Invalid number of command-line arguments.
- Unsupported arithmetic operators.
- Non-numeric operands.
- Dynamic memory allocation failures.
- Division by zero.

## Learning Outcomes

Through this project, the following programming concepts were implemented and practiced:

- Understanding and implementing doubly linked lists.
- Working with pointers and double pointers.
- Managing memory dynamically using `malloc()` and `free()`.
- Performing arithmetic operations without relying on built-in numeric data types for the complete operands.
- Implementing carry and borrow logic.
- Comparing large integers.
- Organizing a C project into multiple source and header files.
- Handling command-line arguments and validating user inputs.
- Developing modular and reusable functions.
- Using a Makefile to automate compilation.

## Future Enhancements

- Support for decimal numbers.
- Support for negative input operands.
- Displaying both quotient and remainder during division.
- Improved input validation and error reporting.
- Additional arithmetic operations such as modulus and exponentiation.

## Author

**Anaswara Jathish**

GitHub: [anaswara004](https://github.com/anaswara004)