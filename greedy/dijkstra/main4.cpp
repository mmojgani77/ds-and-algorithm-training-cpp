#include <iostream>
#include <queue>
#include "heap.h"

using namespace std;

struct GraphNode
{
    int id;
    int dist;
    GraphNode(int id) : id(id), dist(INT_MAX) {}
};

struct GraphEdge
{
    GraphNode *destination = nullptr;
    int weight = INT_MAX;
    GraphEdge *next = nullptr;
};

class WeightedGraph
{
private:
    int n;
    int *visited;
    vector<GraphNode *> nodes;
    GraphEdge **edges;

    void AddDirectedEdge(int sourceId, int destinationId, int weight)
    {
        GraphEdge *node = new GraphEdge();
        node->next = nullptr;
        node->destination = this->nodes[destinationId];
        node->weight = weight;

        if (edges[sourceId] == nullptr)
        {
            edges[sourceId] = node;
            return;
        }

        node->next = edges[sourceId];
        edges[sourceId] = node;
    }

public:
    WeightedGraph(int n)
    {
        this->n = n;
        this->edges = new GraphEdge *[n + 1];
        this->visited = new int[n + 1];
        this->nodes = vector<GraphNode *>(n + 1);
        for (int i = 1; i <= n; i++)
            this->nodes[i] = new GraphNode(i);
    }

    ~WeightedGraph()
    {
        for (int i = 0; i <= this->n; i++)
        {
            delete[] this->edges[i];
        }

        delete[] this->edges;
        delete[] this->visited;
        // delete[] this->nodes;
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

    void addUndirectedEdge(int sourceId, int destinationId, int weight)
    {
        AddDirectedEdge(sourceId, destinationId, weight);
        AddDirectedEdge(destinationId, sourceId, weight);
    }

    int getWeight(int sourceId, int destinationId)
    {
        if (sourceId == destinationId)
            return 0;

        GraphEdge *edge = GetEdge(sourceId, destinationId);

        if (edge == nullptr)
            return INT_MAX;

        return edge->weight;
    }

    GraphNode *GetNode(int id)
    {
        return this->nodes[id];
    }

    GraphNode *GetNotVisitedMinimumDistanceNode()
    {
        GraphNode *node = this->nodes[0];
        for (int i = 1; i <= this->n; i++)
        {
            if (isVisited(node->id))
                continue;

            if (this->nodes[i]->dist < node->dist)
                node = this->nodes[i];
        }
        return node;
    }

    GraphEdge *GetEdge(int sourceId, int destinationId)
    {
        if (sourceId == destinationId)
            return nullptr;

        GraphEdge *ptr = edges[sourceId];
        while (ptr != nullptr)
        {
            if (ptr->destination->id == destinationId)
                break;
            ptr = ptr->next;
        }

        return ptr;
    }

    std::vector<GraphNode *> getNeighbors(int nodeId)
    {
        std::vector<GraphNode *> neighbors;
        GraphEdge *ptr = edges[nodeId];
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
    graph.resetVisits();

    GraphNode *source = graph.GetNode(1);
    source->dist = 0;

    queue<GraphNode *> q({source});

    while (!q.empty())
    {
        GraphNode *node = q.front();
        q.pop();

        // if (graph.isVisited(node->id))
        //     continue;

        vector<GraphNode *> neighbors = graph.getNeighbors(node->id);

        graph.visit(node->id);

        for (int i = 0; i < neighbors.size(); i++)
        {
            GraphNode *neighbor = neighbors[i];

            GraphEdge *edge = graph.GetEdge(node->id, neighbor->id);

            if (node->dist + graph.getWeight(node->id, neighbor->id) < edge->destination->dist)
            {
                edge->destination->dist = node->dist + graph.getWeight(node->id, neighbor->id);
                q.push(neighbor);
            }
            else
            {
                if (graph.isVisited(neighbor->id))
                    continue;

                q.push(neighbor);
            }
        }
    }

    q.push(source);

    graph.resetVisits();

    while (!q.empty())
    {
        GraphNode *node = q.front();
        q.pop();

        if (graph.isVisited(node->id))
            continue;

        graph.visit(node->id);
        cout << "from " << source->id << " to " << node->id << " distance is " << node->dist << endl;
        for (GraphNode *neighbor : graph.getNeighbors(node->id))
        {
            q.push(neighbor);
        }
    }

    return 0;
}