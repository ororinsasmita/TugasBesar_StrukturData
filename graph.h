#pragma once
#include <string>
constexpr int V = 6;
struct Edge {
    int tujuan, jarak;
    Edge *next = nullptr;
};
struct Graph {
    std::string nama[V];
    Edge *adj[V]{};
};
struct Route {
    int jarak = -1, path[V]{}, count = 0;
};
void createGraph(Graph &);
void addEdge(Graph &, int, int, int);
void displayPeta(const Graph &);
Route cariRuteTercepat(const Graph &, int, int);
void printRoute(const Graph &, const Route &);
void clearGraph(Graph &);
