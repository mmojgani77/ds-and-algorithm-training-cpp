#include <iostream>

using namespace std;

int calculateCost(int *d, int i, int j)
{
    if (i == j)
        return 0;

    int min = INT_MAX;
    for (int idx = i; idx < j; idx++)
    {
        int cost = calculateCost(d, i, idx) + calculateCost(d, idx + 1, j) + (d[i - 1] * d[idx] * d[j]);
        if (cost < min)
            min = cost;
    }

    return min;
}

int main()
{
    int d[] = {3, 2, 4, 2, 5};

    cout << calculateCost(d, 1, 4) << endl;
    return 0;
}