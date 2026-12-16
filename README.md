# Stack-Based Calculator – ATmega32

## 1. Project Overview

This project implements an embedded arithmetic calculator using the ATmega32 microcontroller. It allows users to enter arithmetic expressions through a 4×4 matrix keypad and displays both the entered expression and the calculated result on a character LCD.

The calculator supports four basic arithmetic operations:

- Addition (`+`)
- Subtraction (`-`)
- Multiplication (`*`)
- Division (`/`)

A stack-based algorithm is used to handle operator precedence, ensuring that multiplication and division are evaluated before addition and subtraction.

## 2. Hardware Components

- ATmega32 microcontroller
- 4×4 matrix keypad
- Character LCD (CLCD)
- Supporting connections and power supply

## 3. Pin Configuration

| Component | ATmega32 Pins |
|---|---|
| Keypad rows | PB4–PB7 |
| Keypad columns | PD2–PD5 |
| LCD interface | PORTA |


## 4. Software Architecture

The project follows a modular embedded software architecture:

| Layer / Module | Responsibility |
|---|---|
| Application | Handles user input and calculator operations |
| DIO (MCAL) | Configures and controls microcontroller I/O pins |
| Keypad (HAL) | Reads user input from the matrix keypad |
| CLCD (HAL) | Displays expressions, messages, and results |
| Stack Module | Stores operands and operators during expression evaluation |

## 5. Main Features

- Read numerical input from a matrix keypad.
- Display entered expressions on the LCD.
- Support addition, subtraction, multiplication, and division.
- Apply operator precedence for multiplication and division.
- Use a stack to store intermediate operands and operators.
- Detect division-by-zero conditions and display an error message.
- Clear the current calculation using the `C` key.
- Display the calculated result after pressing `=`.

## 6. Keypad Operations

| Key | Function |
|---|---|
| `0–9` | Enter numerical digits |
| `+` | Addition |
| `-` | Subtraction |
| `*` | Multiplication |
| `/` | Division |
| `=` | Calculate and display the result |
| `C` | Clear the current calculation |

## 7. Calculation Algorithm

The calculator uses a stack-based approach to manage arithmetic operations and operator precedence.

### Step 1: Operand Construction
Consecutive numerical inputs are combined to construct an operand:

### Step 2: Operator Handling

When an operator is entered:

- If the previous operator was multiplication or division, that operation is evaluated immediately.
- The resulting operand is pushed onto the stack.
- The newly entered operator is also pushed onto the stack.
- The next operand is then constructed.

### Step 3: Result Calculation

When `=` is pressed:

1. Complete any pending multiplication or division.
2. Push the final operand onto the stack.
3. Process the remaining addition and subtraction operations.
4. Display the final result on the LCD.

### Step 4: Error Handling

Before performing division, the calculator checks whether the divisor is zero.

If the divisor is zero:
- Display an error message.
- Prevent the invalid division operation.
- Reset the calculator state and stack.

## 8. Engineering Concepts Demonstrated

- Embedded C programming.
- ATmega32 peripheral interfacing.
- Matrix keypad interfacing.
- Character LCD interfacing.
- Stack data structure.
- Arithmetic expression evaluation.
- Operator precedence.
- Modular driver architecture.
- Input validation and error handling.

## 9. Limitations and Future Improvements

- Extend operand storage to support larger numerical values.
- Improve support for negative intermediate results.
- Add decimal-number calculations.
- Improve expression validation and handling of invalid input sequences.
- Enhance the calculator to support parentheses.

## 10. Project Objective

The main objective of this project is to apply fundamental data structures and arithmetic expression evaluation techniques in an embedded system, while integrating input and output peripherals through a modular driver architecture.