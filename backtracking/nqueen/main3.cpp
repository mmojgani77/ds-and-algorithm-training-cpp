#include <iostream>

using namespace std;

bool valid(int *board, int k, int l)
{
    for (int i = 1; i < k; i++)
    {
        int j = board[i];

        if (l == j || abs(i - k) == abs(j - l))
            return false;
    }

    return true;
}

void print_board(int *board, int n)
{
    static int count = 0;
    count++;
    int k = 1;
    for (int i = 1; i <= n; i++)
    {
        int realJ = board[i];
        for (int j = 1; j <= n; j++)
        {
            if (j == realJ)
                cout << 1 << "  ";
            else
                cout << 0 << "  ";
        }
        cout << endl;
    }
    cout << endl
         << "-----------" << count << "--------" << endl;
}

void solve(int *board, int k, int n)
{
    for (int l = 1; l <= n; l++)
    {
        if (valid(board, k, l))
        {
            board[k] = l;
            if (k == n)
            {
                print_board(board, n);
                return;
            }
            solve(board, k + 1, n);
        }
    }
}

int main()
{
    const int n = 8;
    int board[n + 1] = {0};

    solve(board, 1, n);

    return 0;
}