#include <iostream>
#include <stdlib.h>
#include <stdio.h>

using namespace std;

int calculate_catalan(int n)
{
    if (n == 0)
        return 1;

    int result = 0;
    for (int i = 1; i <= n; i++)
    {
        result += calculate_catalan(i - 1) * calculate_catalan(n - i);
    }
    return result;
}
int main()
{
    cout << calculate_catalan(5) << endl;
    return 0;
}