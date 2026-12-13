#include "graph.h"
#include <iostream>
void addEdge(Graph &g, int a, int b, int w) {
    if (a < 0 || a >= V || b < 0 || b >= V || w <= 0)
        return;
    g.adj[a] = new Edge{b, w, g.adj[a]};
    g.adj[b] = new Edge{a, w, g.adj[b]};
}
void createGraph(Graph &g) {
    const char *names[] = {"Fountain", "Secret Shop", "Top Lane", "Mid Lane", "Bot Lane", "Jungle"};
    for (int i = 0; i < V; i++)
        g.nama[i] = names[i];
    int e[][3] = {{0, 1, 8}, {0, 3, 10}, {0, 4, 12}, {0, 2, 14}, {1, 2, 5}, {1, 3, 9},
                  {2, 3, 7}, {2, 5, 8},  {3, 4, 7},  {3, 5, 5},  {4, 5, 6}};
    for (auto &x : e)
        addEdge(g, x[0], x[1], x[2]);
}
void displayPeta(const Graph &g) {
    for (int i = 0; i < V; i++) {
        std::cout << i << " " << g.nama[i] << ": ";
        for (auto p = g.adj[i]; p; p = p->next)
            std::cout << g.nama[p->tujuan] << "(" << p->jarak << ") ";
        std::cout << '\n';
    }
}
Route cariRuteTercepat(const Graph &g, int a, int b) {
    Route r;
    if (a < 0 || a >= V || b < 0 || b >= V)
        return r;
    const int INF = 1000000000;
    int d[V], prev[V];
    bool used[V]{};
    for (int i = 0; i < V; i++) {
        d[i] = INF;
        prev[i] = -1;
    }
    d[a] = 0;
    for (int k = 0; k < V; k++) {
        int u = -1;
        for (int i = 0; i < V; i++)
            if (!used[i] && (u == -1 || d[i] < d[u]))
                u = i;
        if (u == -1 || d[u] == INF)
            break;
        used[u] = true;
        for (auto p = g.adj[u]; p; p = p->next)
            if (!used[p->tujuan] && d[u] + p->jarak < d[p->tujuan]) {
                d[p->tujuan] = d[u] + p->jarak;
                prev[p->tujuan] = u;
            }
    }
    if (d[b] == INF)
        return r;
    r.jarak = d[b];
    int rev[V], n = 0;
    for (int u = b; u != -1; u = prev[u])
        rev[n++] = u;
    while (n)
        r.path[r.count++] = rev[--n];
    return r;
}
void printRoute(const Graph &g, const Route &r) {
    if (r.jarak < 0) {
        std::cout << "Tidak ada rute";
        return;
    }
    for (int i = 0; i < r.count; i++) {
        if (i)
            std::cout << " -> ";
        std::cout << g.nama[r.path[i]];
    }
}
void clearGraph(Graph &g) {
    for (auto &head : g.adj)
        while (head) {
            auto p = head;
            head = p->next;
            delete p;
        }
}
