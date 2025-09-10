#include <algorithm>
#include <iostream>
#include <string>
using namespace std;

void permute(string &str, int l, int r) {
  if (l == r) {
    cout << str << endl;
  } else {
    for (int i = l; i <= r; i++) {
      swap(str[l], str[i]);
      permute(str, l + 1, r);
      swap(str[l], str[i]); // backtrack
    }
  }
}

int main() {
  string s = "ABC";
  cout << "Permutations of " << s << ":" << endl;
  permute(s, 0, s.size() - 1);
  return 0;
}