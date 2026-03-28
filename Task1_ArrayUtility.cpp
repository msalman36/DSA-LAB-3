// ============================================================
// Task 1: ArrayUtility Class
// ============================================================

#include <iostream>
using namespace std;

// ============================================================
// Class: ArrayUtility
// Description: Provides basic utility operatons on a
//              one-dimentional integer array.
// ============================================================
class ArrayUtility {
public:

    // --------------------------------------------------------
    // Function: findMax
    // Description: Returns the maximun value in array A
    //              between index i and j (inclusive)
    // Parameters:
    //   A - the integer array
    //   i - starting index
    //   j - ending index
    // --------------------------------------------------------
    int findMax(int A[], int i, int j) {
        int maxVal = A[i];
        for (int k = i + 1; k <= j; k++) {
            if (A[k] > maxVal) {
                maxVal = A[k];
            }
        }
        return maxVal;
    }

    // --------------------------------------------------------
    // Function: findMaxPos
    // Description: Returns the index/position of the maximun
    //              value in array A between index i and j
    // Parameters:
    //   A - the integer array
    //   i - starting index
    //   j - ending index
    // --------------------------------------------------------
    int findMaxPos(int A[], int i, int j) {
        int maxPos = i;
        for (int k = i + 1; k <= j; k++) {
            if (A[k] > A[maxPos]) {
                maxPos = k;
            }
        }
        return maxPos;
    }

    // --------------------------------------------------------
    // Function: findMin
    // Description: Returns the minimun value in array A
    //              between index i and j (inclusive).
    // Parameters:
    //   A - the integer array
    //   i - starting index
    //   j - ending index
    // --------------------------------------------------------
    int findMin(int A[], int i, int j) {
        int minVal = A[i];
        for (int k = i + 1; k <= j; k++) {
            if (A[k] < minVal) {
                minVal = A[k];
            }
        }
        return minVal;
    }

    // --------------------------------------------------------
    // Function: findMinPos
    // Description: Returns the index/position of the minimum
    //              value in array A between index i and j.
    // Parameters:
    //   A - the integer array
    //   i - starting index
    //   j - ending index
    // --------------------------------------------------------
    int findMinPos(int A[], int i, int j) {
        int minPos = i;
        for (int k = i + 1; k <= j; k++) {
            if (A[k] < A[minPos]) {
                minPos = k;
            }
        }
        return minPos;
    }

    // --------------------------------------------------------
    // Function: swap
    // Description: Swaps the elemants at positions i and j
    //              in array A
    // Parameters:
    //   A - the integer array
    //   i - index of first element
    //   j - index of second element
    // --------------------------------------------------------
    void swap(int A[], int i, int j) {
        int temp = A[i];
        A[i] = A[j];
        A[j] = temp;
    }

    // --------------------------------------------------------
    // Function: shiftRight
    // Description: Shifts elemants to the right from index i
    //              to j. Each element at position k moves to
    //              k+1 for i <= k < j. Position i is left
    //              unchaned (its value is duplicated).
    // Parameters:
    //   A - the integer array
    //   i - starting index
    //   j - ending index
    // --------------------------------------------------------
    void shiftRight(int A[], int i, int j) {
        // Move from right to left to avoid overwritng
        for (int k = j - 1; k >= i; k--) {
            A[k + 1] = A[k];
        }
        // Position i is left unchanged (as per specification)
    }

    // --------------------------------------------------------
    // Function: shiftLeft
    // Description: Shifts elemants to the left from index j
    //              down to i. Each element at position k moves
    //              to k-1 for i < k <= j. Position j is left
    //              unchaned (its value is duplicated).
    // Parameters:
    //   A - the integer array
    //   i - starting index
    //   j - ending index
    // --------------------------------------------------------
    void shiftLeft(int A[], int i, int j) {
        // Move from left to right to avoid overwritng
        for (int k = i + 1; k <= j; k++) {
            A[k - 1] = A[k];
        }
        // Position j is left unchanged (as per specification)
    }
};

// ============================================================
// Helper: printArray
// Description: Prints the contents of array A of given size
// Parameters:
//   A    - the integer array
//   size - no of elements to print
// ============================================================
void printArray(int A[], int size) {
    cout << "[ ";
    for (int i = 0; i < size; i++) {
        cout << A[i];
        if (i < size - 1) cout << ", ";
    }
    cout << " ]" << endl;
}

// ============================================================
// main: Demonstrates and tests all ArrayUtility methods
// ============================================================
int main() {
    ArrayUtility util;

    int A[] = { 5, 3, 8, 1, 9, 2, 7, 4, 6 };
    int size = 9;

    cout << "==============================" << endl;
    cout << "  ArrayUtility - Task 1 Demo  " << endl;
    cout << "==============================" << endl;

    cout << "\nOriginal Array: ";
    printArray(A, size);

    // --- findMax ---
    cout << "\nfindMax(A, 0, 8)    = " << util.findMax(A, 0, 8) << endl;
    cout << "findMax(A, 1, 4)    = " << util.findMax(A, 1, 4) << endl;

    // --- findMaxPos ---
    cout << "\nfindMaxPos(A, 0, 8) = " << util.findMaxPos(A, 0, 8) << endl;
    cout << "findMaxPos(A, 1, 4) = " << util.findMaxPos(A, 1, 4) << endl;

    // --- findMin ---
    cout << "\nfindMin(A, 0, 8)    = " << util.findMin(A, 0, 8) << endl;
    cout << "findMin(A, 2, 6)    = " << util.findMin(A, 2, 6) << endl;

    // --- findMinPos ---
    cout << "\nfindMinPos(A, 0, 8) = " << util.findMinPos(A, 0, 8) << endl;
    cout << "findMinPos(A, 2, 6) = " << util.findMinPos(A, 2, 6) << endl;

    // --- swap ---
    cout << "\nBefore swap(A, 0, 4): ";
    printArray(A, size);
    util.swap(A, 0, 4);
    cout << "After  swap(A, 0, 4): ";
    printArray(A, size);

    // Reset array
    int B[] = { 10, 20, 30, 40, 50 };
    int sizeB = 5;

    // --- shiftRight ---
    cout << "\nshiftRight Demo:" << endl;
    cout << "Before shiftRight(B, 1, 4): ";
    printArray(B, sizeB);
    util.shiftRight(B, 1, 4);
    cout << "After  shiftRight(B, 1, 4): ";
    printArray(B, sizeB);

    // --- shiftLeft ---
    int C[] = { 10, 20, 30, 40, 50 };
    cout << "\nshiftLeft Demo:" << endl;
    cout << "Before shiftLeft(C, 1, 4):  ";
    printArray(C, sizeB);
    util.shiftLeft(C, 1, 4);
    cout << "After  shiftLeft(C, 1, 4):  ";
    printArray(C, sizeB);

    cout << "\n==============================" << endl;
    cout << "          Done!               " << endl;
    cout << "==============================" << endl;

    return 0;
}