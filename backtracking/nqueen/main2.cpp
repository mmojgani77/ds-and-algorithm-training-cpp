#include <iostream>

using namespace std;

bool is_in_right_position(int (*board)[9], int i, int j, int n)
{
    for (int k = 1; k <= n; k++)
    {
        if (board[k][j] == 1)
            return false;

        if (board[i][k] == 1)
            return false;
    }

    int ti = i;
    int tj = j;
    while (ti > 0 && ti <= n && tj > 0 && tj <= n)
    {
        if (board[ti][tj] == 1)
            return false;

        ti--;
        tj--;
    }

    ti = i;
    tj = j;
    while (ti > 0 && ti <= n && tj > 0 && tj <= n)
    {
        if (board[ti][tj] == 1)
            return false;

        ti++;
        tj++;
    }

    ti = i;
    tj = j;
    while (ti > 0 && ti <= n && tj > 0 && tj <= n)
    {
        if (board[ti][tj] == 1)
            return false;

        ti++;
        tj--;
    }

    ti = i;
    tj = j;
    while (ti > 0 && ti <= n && tj > 0 && tj <= n)
    {
        if (board[ti][tj] == 1)
            return false;

        ti--;
        tj++;
    }

    return true;
}

void print_board(int (*board)[9], int n)
{
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            cout << board[i][j] << "  ";
        }
        cout << endl;
    }
}

int solve(int (*board)[9], int qi, int qj, int n)
{

    if (qi >= n)
        return 1;

    int solutions = 0;
    for (int j = 1; j <= n; j++)
    {
        if (is_in_right_position(board, qi + 1, j, n))
        {
            board[qi + 1][j] = 1;
            if (solve(board, qi + 1, j, n) == 1)
            {
                solutions += 1;
                // static int c = 0;
                // c++;
                print_board(board, n);
                // cout << endl
                //      << "------------" << c << "-------------" << endl;
            }
            board[qi + 1][j] = 0;
        }
    }

    return solutions;
}

int main()
{
    const int n = 8;
    int board[n + 1][n + 1] = {0};

    cout << endl
         << solve(board, 0, 0, n) << endl;
    // print_board(board, n);

    return 0;
}