#include <cstdlib>
#include <iostream>
#include <ostream>
#include <stdio.h>
#include <stdlib.h>

using namespace std;

int main() {
  int arr[3][3] = {1, 2, 3, 4, 5, 6, 7, 8, 9};

  for (int x = 0; x < 3; x++) {
    for (int y = 0; y < 3; y++) {
      cout << arr[x][y] << " = ";
      cout << *(*arr + (x * 3 + y)) << endl;
    }
  }

  return 0;
}