
// Task 2: Two Stacks in One Array
// ============================================================
// Approach:
//   Stack 1 grows from the LEFT  (index 0 onwards)
//   Stack 2 grows from the RIGHT (index SIZE-1 downwards)
//   This is the most efficient use of a single array for
//   two stacks - space is fully shared and no fixed split.
// ============================================================

#include <iostream>
using namespace std;

// ============================================================
// Class: TwoStacks
// Description: Implements two stacks inside a single array.
//              Stack 1 grows from the left end
//              Stack 2 grows from the right end
// ============================================================
class TwoStacks {
private:
    static const int SIZE = 100;  // Total array capacity
    int arr[SIZE];                // Shared array for both stacks
    int top1;                     // Top pointer for Stack 1
    int top2;                     // Top pointer for Stack 2

public:

    // --------------------------------------------------------
    // Constructor: TwoStacks
    // Description: Initializs both stack pointers.
    //              top1 starts at -1 (stack 1 is empty)
    //              top2 starts at SIZE (stack 2 is empty)
    // --------------------------------------------------------
    TwoStacks() {
        top1 = -1;
        top2 = SIZE;
    }

    // --------------------------------------------------------
    // Function: push1
    // Description: Pushes integer x onto Stack 1.
    //              Stack 1 grows from the left (index 0+)
    // Parameters:
    //   x - the integer value to push onto Stack 1
    // --------------------------------------------------------
    void push1(int x) {
        // Check if there is space beetween the two stack tops
        if (top1 + 1 < top2) {
            top1++;
            arr[top1] = x;
        }
        else {
            cout << "Stack Overflow! No space left." << endl;
        }
    }

    // --------------------------------------------------------
    // Function: push2
    // Description: Pushes integer x onto Stack 2.
    //              Stack 2 grows from the right (index SIZE-1-)
    // Parameters:
    //   x - the integer value to push onto Stack 2
    // --------------------------------------------------------
    void push2(int x) {
        // Check if there is space beetween the two stack tops
        if (top2 - 1 > top1) {
            top2--;
            arr[top2] = x;
        }
        else {
            cout << "Stack Overflow! No space left." << endl;
        }
    }

    // --------------------------------------------------------
    // Function: pop1
    // Description: Pops and returns the top elemant of Stack 1.
    //              Returns -1 if Stack 1 is empty
    // --------------------------------------------------------
    int pop1() {
        if (top1 >= 0) {
            int poppedVal = arr[top1];
            top1--;
            return poppedVal;
        }
        else {
            // Stack 1 is empty
            return -1;
        }
    }

    // --------------------------------------------------------
    // Function: pop2
    // Description: Pops and returns the top elemant of Stack 2.
    //              Returns -1 if Stack 2 is empty
    // --------------------------------------------------------
    int pop2() {
        if (top2 < SIZE) {
            int poppedVal = arr[top2];
            top2++;
            return poppedVal;
        }
        else {
            // Stack 2 is empty
            return -1;
        }
    }
};

// ============================================================
// main: Demonstrates TwoStacks with the assignment example
//       and additional test cases.
// ============================================================
int main() {
    TwoStacks ts;

    cout << "==============================" << endl;
    cout << "  Two Stacks in One Array     " << endl;
    cout << "==============================" << endl;

    // --- Assignment Example ---
    cout << "\n-- Assignment Example --" << endl;
    ts.push1(2);   // Stack1: {2}
    ts.push1(3);   // Stack1: {2, 3}
    ts.push2(4);   // Stack2: {4}

    cout << "pop1() = " << ts.pop1() << endl;  // Expected: 3
    cout << "pop2() = " << ts.pop2() << endl;  // Expected: 4
    cout << "pop2() = " << ts.pop2() << endl;  // Expected: -1 (empty)

    // --- Additional Test Cases ---
    cout << "\n-- Additional Tests --" << endl;

    TwoStacks ts2;
    ts2.push1(10);
    ts2.push1(20);
    ts2.push2(100);
    ts2.push2(200);

    cout << "pop1() = " << ts2.pop1() << endl;   // Expected: 20
    cout << "pop1() = " << ts2.pop1() << endl;   // Expected: 10
    cout << "pop1() = " << ts2.pop1() << endl;   // Expected: -1 (empty)
    cout << "pop2() = " << ts2.pop2() << endl;   // Expected: 200
    cout << "pop2() = " << ts2.pop2() << endl;   // Expected: 100

    cout << "\n==============================" << endl;
    cout << "          Done!               " << endl;
    cout << "==============================" << endl;

    return 0;
}