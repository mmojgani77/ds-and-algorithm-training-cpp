#include <iostream>
#include <queue>
#include "heap.h"

using namespace std;

struct GraphEdge
{
    int destination;
    int weight = INT_MAX;
    GraphEdge *next = nullptr;
};

class WeightedGraph
{
private:
    GraphEdge **graph;
    int n;
    int *visited;

    void AddDirectedEdge(int source, int destination, int weight)
    {
        GraphEdge *node = new GraphEdge();
        node->next = nullptr;
        node->destination = destination;
        node->weight = weight;

        if (graph[source] == nullptr)
        {
            graph[source] = node;
            return;
        }

        node->next = graph[source];
        graph[source] = node;
    }

public:
    WeightedGraph(int n)
    {
        this->n = n;
        this->graph = new GraphEdge *[n + 1];
        this->visited = new int[n + 1];
    }

    ~WeightedGraph()
    {
        for (int i = 0; i <= this->n; i++)
            delete[] this->graph[i];

        delete[] this->graph;
        delete[] this->visited;
    }

    int nodesCount()
    {
        return this->n;
    }

    void resetVisits()
    {
        for (int i = 0; i <= this->n; i++)
            this->visited[i] = false;
    }

    bool isVisited(int nodeId)
    {
        return this->visited[nodeId];
    }

    void visit(int nodeId)
    {
        this->visited[nodeId] = true;
    }

    void addUndirectedEdge(int source, int destination, int weight)
    {
        AddDirectedEdge(source, destination, weight);
        AddDirectedEdge(destination, source, weight);
    }

    int getWeight(int source, int destination)
    {
        if (source == destination)
            return 0;

        GraphEdge *ptr = graph[source];
        while (ptr != nullptr)
        {
            if (ptr->destination == destination)
                return ptr->weight;
            ptr = ptr->next;
        }
        return INT_MAX;
    }

    std::vector<int> getNeighbors(int nodeId)
    {
        std::vector<int> neighbors;
        GraphEdge *ptr = graph[nodeId];
        while (ptr != nullptr)
        {
            neighbors.push_back(ptr->destination);
            ptr = ptr->next;
        }
        return neighbors;
    }
};

WeightedGraph createGraph()
{
    WeightedGraph costs(6);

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

int main()
{
    WeightedGraph graph = createGraph();

    int src = 1;
    queue<int> q({src});

    graph.resetVisits();

    int distance[graph.nodesCount() + 1];

    for (int nodeId = 0; nodeId <= graph.nodesCount(); nodeId++)
        distance[nodeId] = INT_MAX;

    while (!q.empty())
    {
        int nodeId = q.front();
        q.pop();

        if (graph.isVisited(nodeId))
            continue;

        cout << "node : " << nodeId << endl;
        graph.visit(nodeId);

        int minPathIdx = 0;

        for (int i = 1; i <= graph.nodesCount(); i++)
        {
            if (!graph.isVisited(i) && distance[i] < distance[minPathIdx])
            {
                minPathIdx = i;
            }
        }

        for (int neighbor : graph.getNeighbors(nodeId))
        {
            q.push(neighbor);
            if (distance[minPathIdx] +)
        }
    }

    return 0;
}

// int d[graph.nodesCount() + 1];

// for (int nodeId = 0; nodeId <= graph.nodesCount(); nodeId++)
//     d[nodeId] = INT_MAX;

// Heap::HeapTree heap(graph.nodesCount());

// Heap::HeapNode *minNode;
// do
// {
//     minNode = &heap.Remove();
// } while (!heap.IsEmpty() && minNode->cost > d[minNode->dst]);

// int minimumPathCost = d[minNode->dst];

// if (minimumPathCost + graph.getWeight(minNode->dst, neighbor) < d[neighbor])
// {
// }