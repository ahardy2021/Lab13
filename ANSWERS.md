1. Describe wordBuilder in terms of Big-O notation.
I'll rewrite this into C++ with a minor change to use vectors and an inverted if clause to reduce nesting.
```c++
vector<string> wordBuilder(const vector<string> array) {
  vector<string> collection;
  for (int i = 0; i < array.size(); i++) {
    for (int j = 0; j < array.size(); j++) {
      if (i == j) continue; // this is just an inverted if clause
      collection.push_back(array[i] + array[j]);
      // i guess that's a good reason to implement a string operator
    }
  }
} 
```
Here, it's pretty clear we're still allocating an array about as large as `array.Count * array.Count`. The space complexity approaches $O(N^2)$ pretty clearly.
2. I'll rewrite the function here again, also using a vector.
```cpp
template<typename T>
vector<T> reverse(const vector<T> array) {
  vector<T> newArray;
  for (int i = array.size() - 1; i >= 0; i--) {
    newArray.push_back(array[i]);
  }
  return newArray;
}
```
This is obviously going to take $O(N)$ space due to the additional array allocation.
3. Create a new function to reverse it in $O(1)$ space.
I'm fairly sure the only way to do this with a constant space constraint is to make a wrapper for the array which holds a reference to it or reverse it in place. I'll do the latter here for simplicity.
```cpp
template<typename T>
vector<T> reverse(vector<T>& array) {
  int swaps = array.size() / 2; // this MUST BE the correct # swaps
  for (int i = 0; i < swaps; i++) {
    int backIndex = array.size() - 1 - i;
    std::swap(array[i], array[backIndex]);
  }
  return array;
}
```
Flipping the array is functionally the same as reversing it, and can be done in-place by simply swapping elements from the front and back. I've marked `array` as being an l-value here, since reversing a non-lvalue in this context doesn't make sense, as you still need to read that same array to make use of the reversed elements.
4. 
| Version | Time Complexity | Space Complexity |
| ------- | --------------- | ---------------- |
| Ver. 1  | $O(N)$          | $O(N)$           |
| Ver. 2  | $O(N)$          | $O(1)$[^1]       |
| Ver. 3  | $O(N)$          | $O(N)$[^2]       |

[^1]: Or $O(N)$ if you don't specify lvalues or rvalues.
[^2]: Or $O(N^2)$ if you don't specify lvalues or rvalues.