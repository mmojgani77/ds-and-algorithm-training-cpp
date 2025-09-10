#include <iostream>
#include <array>
#include <climits>
#include "heap.h"

using namespace std;

class WeightedGraph
{
private:
    std::vector<std::vector<int>> graph;
    int n;

    bool IsNeighbors(int node1, int node2)
    {
        return this->getWeight(node1, node2) != INT_MAX && node1 != node2;
    }

public:
    WeightedGraph(int n)
    {
        this->n = n;
        this->graph = std::vector<vector<int>>(n + 1);
        for (int i = 1; i <= n; i++)
        {
            this->graph[i] = vector<int>(n + 1);
            for (int j = 1; j <= n; j++)
                this->graph[i][j] = i == j ? 0 : INT_MAX;
        }
    }

    void addUndirectedEdge(int source, int destination, int weight)
    {
        this->graph[source][destination] = this->graph[destination][source] = weight;
    }

    int getWeight(int source, int destination)
    {
        return this->graph[source][destination];
    }

    std::vector<int> getNeighbors(int node)
    {
        std::vector<int> neighbors;

        for (int i = 1; i <= this->n; i++)
            if (this->IsNeighbors(node, i))
                neighbors.push_back(i);

        return neighbors;
    }
};

WeightedGraph createGraph(int n)
{
    WeightedGraph costs(n);

    costs.addUndirectedEdge(1, 2, 1);
    costs.addUndirectedEdge(1, 3, 5);

    costs.addUndirectedEdge(2, 3, 3);
    costs.addUndirectedEdge(2, 4, 10);
    costs.addUndirectedEdge(2, 5, 8);

    costs.addUndirectedEdge(3, 5, 2);

    costs.addUndirectedEdge(4, 5, 3);
    costs.addUndirectedEdge(4, 6, 2);

    costs.addUndirectedEdge(5, 6, 7);

    return costs;
}

// int findMin(int d[7], int n, bool visited[7])
// {
//     int i;

//     for (i = 1; i <= n; i++)
//         if (!visited[i])
//             break;

//     if (i > n)
//         return -1;

//     int minIdx = i;

//     for (; i <= n; i++)
//     {
//         if (!visited[i] && d[i] < d[minIdx])
//             minIdx = i;
//     }

//     return minIdx;
// }

int findMin(int d[7], int n, bool visited[7])
{
    int i;

    for (i = 1; i <= n; i++)
        if (!visited[i])
            break;

    if (i > n)
        return -1;

    int minNode = i;

    for (; i <= n; i++)
    {
        if (!visited[i] && d[i] < d[minNode])
            minNode = i;
    }

    return minNode;
}

int main()
{
    int n = 6;
    Heap::HeapTree heap(n);
    auto costGraph = createGraph(n);

    bool visited[7] = {};
    int d[7] = {};

    int src = 1;

    for (int i = 1; i <= n; i++)
        d[i] = INT_MAX;

    d[src] = 0;
    heap.Insert(Heap::HeapNode(1, 0));

    while (!heap.IsEmpty())
    {
        Heap::HeapNode minHeapNode = heap.Remove();

        int currentNode = minHeapNode.dst;

        if (minHeapNode.cost > d[currentNode])
            continue;

        int minimumPathCost = d[currentNode];
        visited[currentNode] = true;

        for (int neighbor : costGraph.getNeighbors(currentNode))
        {
            if (visited[neighbor])
                continue;

            if (d[neighbor] > minimumPathCost + costGraph.getWeight(currentNode, neighbor))
            {
                d[neighbor] = minimumPathCost + costGraph.getWeight(currentNode, neighbor);
                heap.Insert(Heap::HeapNode(neighbor, d[neighbor]));
            }
        }
    }

    return 0;
}

// while (true)
// {
//     if (heap.IsEmpty())
//         break;

//     Heap::HeapNode minNode = heap.Remove();
//     // int minNode = findMin(d, n, visited);

//     // if (minNode == -1)
//     //     break;

//     int minimumPathCost = d[minNode];
//     visited[minNode] = true;

//     for (int neighbor : costGraph.getNeighbors(minNode))
//     {
//         if (visited[neighbor])
//             continue;

//         if (minimumPathCost + costGraph.getWeight(minNode, neighbor) < d[neighbor])
//             d[neighbor] = minimumPathCost + costGraph.getWeight(minNode, neighbor);
//     }
// }
