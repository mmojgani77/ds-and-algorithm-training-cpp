#include <iostream>
#include <ostream>
#include <stdio.h>
#include <stdlib.h>

using namespace std;

int movementCount = 0;
void toh(int diskNum, char source, char destination, char aux) {

  if (diskNum <= 0)
    return;

  toh(diskNum - 1, source, aux, destination);
  cout << "MOVE " << source << " TO " << destination << endl;
  movementCount++;
  toh(diskNum - 1, aux, destination, source);
}
int main() {
  toh(3, 'A', 'C', 'B');
  cout << endl << "With " << movementCount + 1 << " movement" << endl;
  return 0;
}