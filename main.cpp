#include <iostream>
#include <vector>

using namespace std;

int main() {
    std::cout << "Hello, World!" << std::endl;
    return 0;
}

// CLang wanted me to use a range-based for loop
// but that's not an algorithmic translation.
// Look i know it copies for each invocation but I think this might be
// called with an inlined value at some point. Maybe you're writing Haskell!
/**
 * Doubles the contents of an array without mutating it.
 * Space complexity is O(N).
 * @param array Array to be doubled.
 * @return The doubled array.
 */
vector<int> doubleArray1(const vector<int>& array) {
    vector<int> newArray;
    for (int i = 0; i < array.size(); i++) {
        newArray.push_back(array[i] * 2);
    }
    return newArray;
}

/**
 * Rvalue binding for the above function.
 * @param array Array to be doubled.
 * @return Doubled array.
 */
vector<int> doubleArray1(const vector<int>&& array) {return doubleArray1(array);}

// This very much requires a lvalue to be passed in... except it also
// returns the parameter. Gosh darn it!
/**
 * Doubles an array in-place.
 * Necessarily takes an l-value to actually have O(1) memory complexity.
 *
 * Original function should have O(1) space complexity.
 * @param array Array to be doubled
 * @return The doubled array.
 */
vector<int> doubleArray2(vector<int>& array) {
    for (int i = 0; i < array.size(); i++) {
        array[i] *= 2;
    }
    return array;
}

/**
 * Doubles an rvalue int vector. Needs a separate declaration for binding reasons.
 * @param array Array to double.
 * @return Doubled array.
 */
vector<int> doubleArray2(vector<int>&& array) {
    return doubleArray2(array);
}

/**
 * Recursively doubles an array in place. Takes O(N) memory despite lvalue-passing
 * due to requiring N recursive calls.
 *
 * @param array Array to double.
 * @param index Index to start from. Don't set this yourself.
 * @return The doubled array.
 */
vector<int> doubleArray3(vector<int>& array, const int index = 0) {
    if (index >= array.size()) {return array;}
    array[index] *= 2;
    doubleArray3(array, index + 1);
    return array;
}

/**
 * Rvalue binding for the above function.
 * @param array Array to double.
 * @param index Index to start from. Don't set this.
 * @return The doubled array.
 */
vector<int> doubleArray3(vector<int>&& array, const int index = 0) {
    doubleArray3(array, index); // this DOES technically bind rvalues into lvalues.

    return array;
}