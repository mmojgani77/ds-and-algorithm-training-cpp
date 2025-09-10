#include <iostream>
#include <algorithm>

using namespace std;

template <size_t R, size_t C>
void display(int (&maze)[R][C])
{
    cout << endl;
    for (int i = 1; i < R; i++)
    {
        for (int j = 1; j < C; j++)
        {
            if (maze[i][j] == 1)
                // cout << "# ";
                cout << "\x1b[41m" << "   " << "\x1b[0m";
            else if (maze[i][j] == 2)
                // cout << "* ";
                cout
                    << "\x1b[32m" << " * " << "\x1b[0m";
            else
                cout << "   ";
            // cout
            //     << "\x1b[41m" << "  " << "\x1b[0m";
        }
        cout << endl;
    }
    cout << endl;
    cout << "------------------------" << endl;
}

template <size_t R, size_t C>
void solve(int (&maze)[R][C], int si, int sj, int di, int dj, vector<pair<int, int>> *path)
{
    if (si < 1 || si >= R || sj < 1 || sj >= C || maze[si][sj] != 0)
        return;

    maze[si][sj] = 2;
    path->push_back(pair<int, int>(si, sj));

    if (si == di && sj == dj)
    {
        display(maze);
        maze[si][sj] = 0;
        for (auto p : *path)
            cout << "(" << p.first << ", " << p.second << ")" << " -> ";
        cout << endl;
        return;
    }

    solve(maze, si, sj + 1, di, dj, path);

    solve(maze, si + 1, sj, di, dj, path);

    solve(maze, si, sj - 1, di, dj, path);

    solve(maze, si - 1, sj, di, dj, path);

    maze[si][sj] = 0;

    path->pop_back();
}

int main()
{
    const int n = 7;
    int maze[n + 1][n + 1] = {
        {1, 0},
        {1, 0, 0, 0, 1},
        {1, 1, 0, 1, 0, 1, 1},
        {1, 1, 0, 1, 0, 0, 1},
        {1, 0, 0, 0, 1, 0, 1},
        {1, 0, 1, 1, 1, 0, 1, 1},
        {1, 0, 0, 0, 1},
        {1, 1, 1, 0, 0, 0, 1},
    };
    vector<pair<int, int>> path;
    solve(maze, 1, 1, 7, 7, &path);
    // display(maze);
    return 0;
}