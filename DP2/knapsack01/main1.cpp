#include <iostream>

using namespace std;

int knapsack(int *profit, int *weight, int i, int m)
{
    if (i <= 0 || m <= 0)
        return 0;

    int profit1 = knapsack(profit, weight, i - 1, m);

    if (m - weight[i] < 0)
        return profit1;

    int profit2 = knapsack(profit, weight, i - 1, m - weight[i]) + profit[i];

    return profit1 > profit2 ? profit1 : profit2;
}

int main()
{
    const int n = 4;
    int m = 5;

    int profit[n + 1] = {0, 6, 5, 3, 8};
    int weight[n + 1] = {0, 1, 2, 1, 2};

    cout << endl
         << knapsack(profit, weight, n, m) << endl;

    return 0;
}