#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <limits>
#include <algorithm>
#include <functional>
using namespace std;

class Graph {
    struct Edge {
        int to;
        int weight;
        Edge(int t, int w) : to(t), weight(w) {}
    };

    vector<string> names;
    vector< vector<Edge> > adj;   // >> ke beech space

    int indexOf(const string &name) const {
        for (size_t i = 0; i < names.size(); i++)
            if (names[i] == name) return (int)i;
        return -1;
    }

    void dfsRec(int u, vector<bool> &visited) const {
        visited[u] = true;
        cout << names[u] << " ";
        for (size_t i = 0; i < adj[u].size(); i++) {
            int to = adj[u][i].to;
            if (!visited[to]) dfsRec(to, visited);
        }
    }

public:
    void addPlace(const string &name) {
        if (indexOf(name) != -1) { cout << name << " already exists.\n"; return; }
        names.push_back(name);
        adj.push_back(vector<Edge>());
    }

    void addRoute(const string &a, const string &b, int weight) {
        int u = indexOf(a), v = indexOf(b);
        if (u == -1 || v == -1) { cout << "Both places must exist first.\n"; return; }
        if (weight <= 0)        { cout << "Weight must be positive.\n"; return; }
        adj[u].push_back(Edge(v, weight));
        adj[v].push_back(Edge(u, weight));
    }

    void display() const {
        for (size_t i = 0; i < names.size(); i++) {
            cout << names[i] << " -> ";
            for (size_t j = 0; j < adj[i].size(); j++)
                cout << names[adj[i][j].to] << "(" << adj[i][j].weight << ") ";
            cout << "\n";
        }
    }

    void DFS(const string &start) const {
        int s = indexOf(start);
        if (s == -1) { cout << "Place not found.\n"; return; }
        vector<bool> visited(names.size(), false);
        cout << "DFS: ";
        dfsRec(s, visited);
        cout << "\n";
    }

    void BFS(const string &start) const {
        int s = indexOf(start);
        if (s == -1) { cout << "Place not found.\n"; return; }
        vector<bool> visited(names.size(), false);
        queue<int> q;
        visited[s] = true;
        q.push(s);
        cout << "BFS: ";
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            cout << names[u] << " ";
            for (size_t i = 0; i < adj[u].size(); i++) {
                int to = adj[u][i].to;
                if (!visited[to]) {
                    visited[to] = true;
                    q.push(to);
                }
            }
        }
        cout << "\n";
    }

    void shortestPath(const string &from, const string &to) const {
        int s = indexOf(from), t = indexOf(to);
        if (s == -1 || t == -1) { cout << "Place not found.\n"; return; }

        const int INF = numeric_limits<int>::max();
        int n = (int)names.size();
        vector<int> dist(n, INF), prev(n, -1);
        priority_queue< pair<int,int>, vector< pair<int,int> >, greater< pair<int,int> > > pq;

        dist[s] = 0;
        pq.push(make_pair(0, s));
        while (!pq.empty()) {
            pair<int,int> top = pq.top();
            pq.pop();
            int d = top.first;
            int u = top.second;
            if (d > dist[u]) continue;
            for (size_t i = 0; i < adj[u].size(); i++) {
                int v = adj[u][i].to;
                int w = adj[u][i].weight;
                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    prev[v] = u;
                    pq.push(make_pair(dist[v], v));
                }
            }
        }

        if (dist[t] == INF) { cout << "No route from " << from << " to " << to << ".\n"; return; }

        vector<int> path;
        for (int v = t; v != -1; v = prev[v]) path.push_back(v);
        reverse(path.begin(), path.end());

        cout << "Shortest path (" << dist[t] << "): ";
        for (size_t i = 0; i < path.size(); i++)
            cout << names[path[i]] << (i + 1 < path.size() ? " -> " : "\n");
    }
};

int main() {
    Graph g;
    const char *cities[] = {"Islamabad", "Rawalpindi", "Lahore", "Peshawar", "Multan", "Karachi"};
    for (int i = 0; i < 6; i++)
        g.addPlace(cities[i]);

    g.addRoute("Islamabad", "Rawalpindi", 15);
    g.addRoute("Islamabad", "Peshawar", 180);
    g.addRoute("Rawalpindi", "Lahore", 370);
    g.addRoute("Islamabad", "Lahore", 380);
    g.addRoute("Lahore", "Multan", 340);
    g.addRoute("Multan", "Karachi", 890);

    g.display();
    g.DFS("Islamabad");
    g.BFS("Islamabad");
    g.shortestPath("Peshawar", "Karachi");
    g.shortestPath("Islamabad", "Lahore");
    return 0;
}
