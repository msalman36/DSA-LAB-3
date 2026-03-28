
// Task 3: Infix to Postfix Expression Conversion
// ============================================================
// Operator Precedence (high to low):
//   ^  (exponentiation)   - highest
//   *  /  (multiply/div)  - medium
//   +  -  (add/subtract)  - lowest
//
// Algorithm: Shunting-Yard (using a custom char stack)
// ============================================================

#include <iostream>
using namespace std;

// ============================================================
// Class: CharStack
// Description: A simple stack for characters, used internaly
//              by the infix-to-postfix convertion algorithm.
// ============================================================
class CharStack {
private:
    static const int MAX_SIZE = 200;
    char arr[MAX_SIZE];   // Internal array to store characters
    int topIndex;         // Index of the top element

public:

    // --------------------------------------------------------
    // Constructor: CharStack
    // Description: Initializes an empty stack.
    // --------------------------------------------------------
    CharStack() {
        topIndex = -1;
    }

    // --------------------------------------------------------
    // Function: push
    // Description: Pushes a charactar onto the stack.
    // Parameters:
    //   ch - the character to push
    // --------------------------------------------------------
    void push(char ch) {
        if (topIndex < MAX_SIZE - 1) {
            topIndex++;
            arr[topIndex] = ch;
        }
    }

    // --------------------------------------------------------
    // Function: pop
    // Description: Pops and returns the top charactar.
    //              Returns '\0' if the stack is empty
    // --------------------------------------------------------
    char pop() {
        if (topIndex >= 0) {
            char ch = arr[topIndex];
            topIndex--;
            return ch;
        }
        return '\0';
    }

    // --------------------------------------------------------
    // Function: peek
    // Description: Returns the top charactar without removing
    //              it. Returns '\0' if the stack is empty
    // --------------------------------------------------------
    char peek() {
        if (topIndex >= 0) {
            return arr[topIndex];
        }
        return '\0';
    }

    // --------------------------------------------------------
    // Function: isEmpty
    // Description: Returns true if the stack has no elements.
    // --------------------------------------------------------
    bool isEmpty() {
        return topIndex == -1;
    }
};

// ============================================================
// Function: precedence
// Description: Returns the precedence level of an operater.
//              Higher number = higher precedence
// Parameters:
//   op - the operator charactar
// ============================================================
int precedence(char op) {
    if (op == '^') return 3;
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;  // Not an operator
}

// ============================================================
// Function: isOperator
// Description: Returns true if the character is one of the
//              four supported binary operators or ^.
// Parameters:
//   ch - the character to check
// ============================================================
bool isOperator(char ch) {
    return (ch == '+' || ch == '-' ||
        ch == '*' || ch == '/' ||
        ch == '^');
}

// ============================================================
// Function: isOperand
// Description: Returns true if the character is a letter
//              (a-z or A-Z), treated as an operand.
// Parameters:
//   ch - the character to check
// ============================================================
bool isOperand(char ch) {
    return ((ch >= 'a' && ch <= 'z') ||
        (ch >= 'A' && ch <= 'Z'));
}

// ============================================================
// Function: infixToPostfix
// Description: Converts an infix expression string to its
//              equivalent postfix expression string.
//              Uses the Shunting-Yard algorithm with a
//              custom CharStack.
// Parameters:
//   str - the infix expression as a null-terminated char array
// ============================================================
void infixToPostfix(char str[], char result[]) {
    CharStack operatorStack;  // Stack to hold operators/brackets
    int resultIndex = 0;      // Current write position in result

    // Iterate through each character of the infix expression
    for (int i = 0; str[i] != '\0'; i++) {
        char currentChar = str[i];

        // Case 1: Operand - add directly to result
        if (isOperand(currentChar)) {
            result[resultIndex++] = currentChar;
        }

        // Case 2: Opening parenthesis - push onto stack
        else if (currentChar == '(') {
            operatorStack.push(currentChar);
        }

        // Case 3: Closing parenthesis - pop until '(' is found
        else if (currentChar == ')') {
            while (!operatorStack.isEmpty() &&
                operatorStack.peek() != '(') {
                result[resultIndex++] = operatorStack.pop();
            }
            // Remove the '(' from the stack (discard it)
            if (!operatorStack.isEmpty()) {
                operatorStack.pop();
            }
        }

        // Case 4: Operator
        else if (isOperator(currentChar)) {
            // ^ is right-associative: pop only strictly higher precedence
            // +, -, *, / are left-associative: pop same or higher precedence
            while (!operatorStack.isEmpty() &&
                operatorStack.peek() != '(' &&
                isOperator(operatorStack.peek()) &&
                (currentChar == '^'
                    ? precedence(operatorStack.peek()) > precedence(currentChar)
                    : precedence(operatorStack.peek()) >= precedence(currentChar))) {
                result[resultIndex++] = operatorStack.pop();
            }
            operatorStack.push(currentChar);
        }
    }

    // Pop all remaining operators from the stack to result
    while (!operatorStack.isEmpty()) {
        result[resultIndex++] = operatorStack.pop();
    }

    // Null-terminate the result string
    result[resultIndex] = '\0';
}

// ============================================================
// main: Tests the infixToPostfix function with the assignment
//       example and additional cases.
// ============================================================
int main() {
    const int MAX_EXPR = 200;
    char infix[MAX_EXPR];
    char postfix[MAX_EXPR];

    cout << "==============================" << endl;
    cout << "  Infix to Postfix - Task 3   " << endl;
    cout << "==============================" << endl;

    // --- Assignment Example ---
    cout << "\n-- Assignment Example --" << endl;

    // Copy the test expression manually (no string library used)
    char expr1[] = "a+b*(c^d-e)^(f+g*h)-i";
    infixToPostfix(expr1, postfix);
    cout << "Infix   : " << expr1 << endl;
    cout << "Postfix : " << postfix << endl;
    cout << "Expected: abcd^e-fgh*+^*+i-" << endl;

    // --- Additional Test Cases ---
    cout << "\n-- Additional Tests --" << endl;

    char expr2[] = "a+b*c";
    infixToPostfix(expr2, postfix);
    cout << "\nInfix   : " << expr2 << endl;
    cout << "Postfix : " << postfix << endl;
    cout << "Expected: abc*+" << endl;

    char expr3[] = "(a+b)*(c-d)";
    infixToPostfix(expr3, postfix);
    cout << "\nInfix   : " << expr3 << endl;
    cout << "Postfix : " << postfix << endl;
    cout << "Expected: ab+cd-*" << endl;

    char expr4[] = "a^b^c";
    infixToPostfix(expr4, postfix);
    cout << "\nInfix   : " << expr4 << endl;
    cout << "Postfix : " << postfix << endl;
    cout << "Expected: abc^^ (right-associative)" << endl;

    cout << "\n==============================" << endl;
    cout << "          Done!               " << endl;
    cout << "==============================" << endl;

    return 0;
}