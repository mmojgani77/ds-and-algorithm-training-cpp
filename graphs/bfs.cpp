#include <iostream>
#include "../old/structures/queue.h"
#include "../old/structures/stack.h"

using namespace std;

struct Vertex
{
    int value;
};

struct GraphEdge
{
    Vertex v;
    GraphEdge *next = nullptr;
};

void addDirectEdge(GraphEdge **graph, Vertex i, Vertex j)
{
    GraphEdge *newNode = new GraphEdge;
    newNode->next = nullptr;
    newNode->v = j;

    GraphEdge *ptr = graph[i.value];

    if (ptr == nullptr)
    {
        graph[i.value] = newNode;
        return;
    }

    newNode->next = ptr;
    graph[i.value] = newNode;
}

void addBidirectEdge(GraphEdge **graph, Vertex i, Vertex j)
{
    addDirectEdge(graph, i, j);
    addDirectEdge(graph, j, i);
}

void bfsTraverese(int n, GraphEdge **graph, Vertex i)
{
    bool *visited = new bool[n];
    qu::Queue<GraphEdge *> q;

    cout << i.value << ", ";
    visited[i.value] = 1;

    qu::enqueue(&q, graph[i.value]);

    while (!qu::isEmpty(&q))
    {
        GraphEdge *item = qu::dequeue(&q);
        if (visited[item->v.value])
            continue;

        cout << item->v.value << ", ";
        visited[item->v.value] = true;
        GraphEdge *ptr = graph[item->v.value];
        while (ptr != nullptr)
        {
            qu::enqueue(&q, ptr);
            ptr = ptr->next;
        }
    }

    delete[] visited;
}

void dfsTraverese(int n, GraphEdge **graph, Vertex i)
{
    bool *visited = new bool[n];
    stk::Stack<GraphEdge *> q;

    cout << i.value << ", ";
    visited[i.value] = 1;

    stk::push(&q, graph[i.value]);

    while (!stk::isEmpty(&q))
    {
        GraphEdge *item = stk::pop(&q);
        if (visited[item->v.value])
            continue;

        cout << item->v.value << ", ";
        visited[item->v.value] = true;
        GraphEdge *ptr = graph[item->v.value];
        while (ptr != nullptr)
        {
            stk::push(&q, ptr);
            ptr = ptr->next;
        }
    }

    delete[] visited;
}

int main()
{

    Vertex vertices[8];

    vertices[1] = Vertex{1};
    vertices[2] = Vertex{2};
    vertices[3] = Vertex{3};
    vertices[4] = Vertex{4};
    vertices[5] = Vertex{5};
    vertices[6] = Vertex{6};
    vertices[7] = Vertex{7};

    GraphEdge **graph;
    graph = new GraphEdge *[8];

    addBidirectEdge(graph, vertices[1], vertices[2]);
    addBidirectEdge(graph, vertices[1], vertices[3]);
    addBidirectEdge(graph, vertices[1], vertices[4]);

    addBidirectEdge(graph, vertices[2], vertices[3]);

    addBidirectEdge(graph, vertices[3], vertices[4]);
    addBidirectEdge(graph, vertices[3], vertices[5]);

    addBidirectEdge(graph, vertices[4], vertices[5]);

    addBidirectEdge(graph, vertices[5], vertices[6]);
    addBidirectEdge(graph, vertices[5], vertices[7]);

    cout << endl
         << "bfs : ";

    bfsTraverese(8, graph, vertices[1]);

    cout << endl
         << endl
         << "dfs : ";

    dfsTraverese(8, graph, vertices[1]);

    cout << endl;

    return 0;
}