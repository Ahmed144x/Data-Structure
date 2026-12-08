#include <iostream>
#include <vector>
#include <queue>
#include <string>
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

    // Prim's algorithm with a min-heap: O(E log V)
    void primMST(const string &start) const {
        int s = indexOf(start);
        if (s == -1) { cout << "Place not found.\n"; return; }

        int n = (int)names.size();
        vector<bool> inMST(n, false);

        // heap entry: (weight, (vertex, parent))
        typedef pair<int, pair<int,int> > T;
        priority_queue< T, vector<T>, greater<T> > pq;

        pq.push(make_pair(0, make_pair(s, -1)));
        int total = 0, edgesUsed = 0;

        cout << "Edge\t\t\tWeight\n";
        while (!pq.empty()) {
            T top = pq.top();
            pq.pop();
            int w = top.first;
            int u = top.second.first;
            int p = top.second.second;

            if (inMST[u]) continue;          // already in the tree, skip

            inMST[u] = true;
            if (p != -1) {
                cout << names[p] << " - " << names[u] << "\t\t" << w << "\n";
                total += w;
                edgesUsed++;
            }
            for (size_t i = 0; i < adj[u].size(); i++) {
                int to = adj[u][i].to;
                int wt = adj[u][i].weight;
                if (!inMST[to])
                    pq.push(make_pair(wt, make_pair(to, u)));
            }
        }

        cout << "Total weight of MST: " << total << "\n";
        if (edgesUsed != n - 1)
            cout << "Warning: graph is not connected, only the part reachable from "
                 << start << " is covered.\n";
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
    g.addRoute("Lahore", "Karachi", 1200);

    g.primMST("Islamabad");
    return 0;
}
