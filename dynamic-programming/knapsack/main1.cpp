#include <iostream>

using namespace std;

int maxProfit = INT_MIN;
int *maxProfitSolution = nullptr;

int solve(int idx, int n, int m, int p[], int w[], int *s)
{
    if (idx < 0)
    {
        int profit = 0;
        for (int i = 0; i < n; i++)
        {
            if (s[i] == 1)
            {
                profit += p[i];
            }
        }
        if (profit > maxProfit)
        {
            maxProfit = profit;
            maxProfitSolution = new int[n];
            for (int j = 0; j < n; j++)
            {
                maxProfitSolution[j] = s[j];
            }
        }
        return profit;
    }

    int s1 = solve(idx - 1, n, m, p, w, s);

    m = m - w[idx];

    if (m < 0)
        return s1;

    int *included = new int[n];

    for (int i = 0; i < n; i++)
        included[i] = s[i];

    included[idx] = 1;

    int s2 = solve(idx - 1, n, m, p, w, included);

    if (s1 > s2)
        return s1;
    return s2;
}

int main()
{
    int n = 4;
    // int p[] = {1, 2, 5, 6};
    // int w[] = {2, 3, 4, 5};

    // int p[] = {6, 5, 2, 1};
    // int w[] = {5, 4, 3, 2};
    // int m = 8;

    int p[] = {6, 5, 3, 8};
    int w[] = {1, 2, 1, 2};
    int s[] = {0, 0, 0, 0};
    int m = 5;

    cout << solve(n - 1, n, m, p, w, s) << endl;

    return 0;
}