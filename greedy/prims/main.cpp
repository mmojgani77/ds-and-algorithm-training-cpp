#include <iostream>

using namespace std;

int findMin(int costs[][8], int n, int u)
{
    int minIdx = 1;
    for (int i = 2; i <= n; i++)
        if (costs[u][i] < costs[u][minIdx])
            minIdx = i;
    return minIdx;
}

int findMinNearest(int costs[][8], int n, int *near, bool *selected)
{
    int minIdx;
    int i;
    for (i = 1; i <= n; i++)
    {
        if (selected[i] == false)
        {
            minIdx = i;
            break;
        }
    }
    for (; i <= n; i++)
    {
        if (selected[i])
            continue;

        if (costs[i][near[i]] < costs[minIdx][near[minIdx]])
            minIdx = i;
    }
    return minIdx;
}

// int findMinNearest(int costs[][8], int n, int *near, bool *selected)
// {
//     int j = -1;
//     int min = INT_MAX;
//     int minIdx;
//     for (int i = 1; i <= n; i++)
//     {
//         if (selected[i])
//             continue;

//         if (costs[i][near[i]] < min)
//         {
//             min = costs[i][near[i]];
//             j = i;
//         }
//     }
//     return j;
// }

int calculatePrims(int costs[][8], int n)
{
    bool *selected = new bool[n + 1];
    int *near = new int[n + 1];

    for (int i = 0; i <= n; i++)
        near[i] = INT_MAX;

    int minCost = 0;
    int u = 1;
    int v = findMin(costs, n, u);
    minCost += costs[u][v];
    selected[u] = selected[v] = true;

    for (int i = 1; i <= n; i++)
        near[i] = costs[u][i] < costs[v][i] ? u : v;

    for (int k = 1; k <= n - 2; k++)
    {
        int nearestIdx = findMinNearest(costs, n, near, selected);
        v = nearestIdx;
        u = near[v];
        selected[v] = true;
        minCost += costs[u][v];
        for (int i = 1; i <= n; i++)
        {
            if (selected[i])
            {
                near[i] = INT_MAX;
                continue;
            }

            if (costs[i][v] < costs[i][near[i]])
                near[i] = v;
        }
    }

    delete[] selected;
    delete[] near;

    return -1;
}

int main()
{
    int n = 7;

    int costs[8][8] =
        {
            {0, 0, 0, 0, 0, 0, 0, 0},
            {0, INT_MAX, 28, INT_MAX, INT_MAX, INT_MAX, 10, INT_MAX}, // 1
            {0, 28, INT_MAX, 16, INT_MAX, INT_MAX, INT_MAX, 14},      // 2
            {0, INT_MAX, 16, INT_MAX, 12, INT_MAX, INT_MAX, INT_MAX}, // 3
            {0, INT_MAX, INT_MAX, 12, INT_MAX, 22, INT_MAX, 18},      // 4
            {0, INT_MAX, INT_MAX, INT_MAX, 22, INT_MAX, 25, 24},      // 5
            {0, 10, INT_MAX, INT_MAX, INT_MAX, 25, INT_MAX, INT_MAX}, // 6
            {0, INT_MAX, 14, INT_MAX, 18, 24, INT_MAX, INT_MAX},      // 7
        };

    int minCost = calculatePrims(costs, n);

    return 0;
}