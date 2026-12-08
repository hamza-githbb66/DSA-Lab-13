#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <set>
#include <tuple>
using namespace std;

// Structure to store an edge
struct Edge {
    int u, v, weight;
};

// Comparator for min heap
struct Compare {
    bool operator()(Edge a, Edge b) {
        return a.weight > b.weight;
    }
};

// Weighted undirected graph
class Graph {
public:
    int N;
    vector<vector<pair<int, int>>> adj;
    vector<Edge> edges;

    Graph(int n) {
        N = n;
        adj.resize(N);
    }

    // Add edge in both directions
    void addEdge(int u, int v, int weight) {
        adj[u].push_back({v, weight});
        adj[v].push_back({u, weight});

        edges.push_back({u, v, weight});
    }

    // Display adjacency list
    void displayGraph() {
        cout << "\nAdjacency List:\n";

        for (int i = 0; i < N; i++) {
            cout << i << " -> ";

            for (auto p : adj[i]) {
                cout << "(" << p.first << ", "
                     << p.second << ") ";
            }

            cout << endl;
        }
    }

    // Prim's Algorithm
    long long prim(vector<Edge>& mst) {

        vector<bool> visited(N, false);

        priority_queue<Edge, vector<Edge>, Compare> pq;

        long long totalCost = 0;

        // Start from vertex 0
        visited[0] = true;

        // Insert all edges connected to vertex 0
        for (auto p : adj[0]) {
            pq.push({0, p.first, p.second});
        }

        cout << "\nPrim's MST Edges:\n";

        while (!pq.empty() && mst.size() < N - 1) {

            // Get minimum weight edge
            Edge e = pq.top();
            pq.pop();

            // Skip if destination is already visited
            if (visited[e.v])
                continue;

            visited[e.v] = true;

            mst.push_back(e);
            totalCost += e.weight;

            cout << e.u << " - " << e.v
                 << " : " << e.weight << endl;

            // Insert edges of newly visited vertex
            for (auto p : adj[e.v]) {
                if (!visited[p.first]) {
                    pq.push({e.v, p.first, p.second});
                }
            }
        }

        cout << "Total Cost: " << totalCost << endl;

        return totalCost;
    }

    // Find representative of a set
    int findParent(int x, vector<int>& parent) {

        if (parent[x] == x)
            return x;

        // Path compression
        parent[x] = findParent(parent[x], parent);

        return parent[x];
    }

    // Join two different sets
    void unionSets(int u, int v, vector<int>& parent,
                   vector<int>& size) {

        int rootU = findParent(u, parent);
        int rootV = findParent(v, parent);

        if (rootU == rootV)
            return;

        // Attach smaller set to larger set
        if (size[rootU] < size[rootV])
            swap(rootU, rootV);

        parent[rootV] = rootU;
        size[rootU] += size[rootV];
    }

    // Kruskal's Algorithm
    long long kruskal(vector<Edge>& mst) {

        // Sort edges in ascending order of weight
        sort(edges.begin(), edges.end(),
             [](Edge a, Edge b) {
                 return a.weight < b.weight;
             });

        vector<int> parent(N);
        vector<int> size(N, 1);

        // Initially every vertex is its own parent
        for (int i = 0; i < N; i++) {
            parent[i] = i;
        }

        long long totalCost = 0;

        cout << "\nKruskal's MST Edges:\n";

        for (Edge e : edges) {

            int rootU = findParent(e.u, parent);
            int rootV = findParent(e.v, parent);

            // Select edge only if it does not form a cycle
            if (rootU != rootV) {

                mst.push_back(e);
                totalCost += e.weight;

                unionSets(e.u, e.v, parent, size);

                cout << e.u << " - " << e.v
                     << " : " << e.weight << endl;
            }

            // MST contains N-1 edges
            if (mst.size() == N - 1)
                break;
        }

        cout << "Total Cost: " << totalCost << endl;

        return totalCost;
    }
};

// Compare the edge sets of both MSTs
bool sameEdges(vector<Edge>& primMST,
               vector<Edge>& kruskalMST) {

    set<tuple<int, int, int>> s1, s2;

    // Store smaller vertex first because graph is undirected
    for (Edge e : primMST) {
        s1.insert({min(e.u, e.v),
                   max(e.u, e.v), e.weight});
    }

    for (Edge e : kruskalMST) {
        s2.insert({min(e.u, e.v),
                   max(e.u, e.v), e.weight});
    }

    return s1 == s2;
}

int main() {

    int N, E;

    cout << "Enter number of vertices: ";
    cin >> N;

    cout << "Enter number of edges: ";
    cin >> E;

    Graph g(N);

    cout << "\nEnter edges (source destination weight):\n";

    for (int i = 0; i < E; i++) {
        int u, v, weight;

        cin >> u >> v >> weight;

        g.addEdge(u, v, weight);
    }

    g.displayGraph();

    vector<Edge> primMST;
    vector<Edge> kruskalMST;

    long long primCost = g.prim(primMST);
    long long kruskalCost = g.kruskal(kruskalMST);

    // Compare both MSTs
    cout << "\nComparison of MSTs:\n";

    if (primCost == kruskalCost)
        cout << "Both MST costs are the same.\n";
    else
        cout << "MST costs are different.\n";

    if (sameEdges(primMST, kruskalMST))
        cout << "Both MST edge sets are identical.\n";
    else
        cout << "MST edge sets are different.\n";

    return 0;
}
