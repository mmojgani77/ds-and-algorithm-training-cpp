#include <iostream>

using namespace std;

int main()
{

    int lists[] = {8, 3, 4, 5, 6};
    priority_queue<int, vector<int>, greater<int>> pq;

    for (int item : lists)
        pq.push(item);

    int sum = 0;
    while (!pq.empty() && pq.size() > 1)
    {
        int list1 = pq.top();
        pq.pop();
        int list2 = pq.top();
        pq.pop();
        pq.push(list1 + list2);
        sum += list1 + list2;
    }

    cout << sum << endl;

    return 0;
}