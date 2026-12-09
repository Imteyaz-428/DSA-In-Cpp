#include <iostream>
#include <vector>
#include <climits>
#include <queue>
using namespace std;

class Edge {
public:
    int wt;
    int v;
    Edge(int v, int wt) {
        this->v = v;
        this->wt = wt;
    }
};

class Graph {
public:
    int V;
    vector<vector<Edge>> adj;
    Graph(int V) {
        this->V = V;
        adj.resize(V);
    }

    void addEdge(int u, int v, int wt) {
        adj[u].push_back({v, wt});
    }

    void toposort() {
        vector<int> indegree(V, 0);
        for (int u = 0; u < V; u++) {
            for (Edge v : adj[u]) {
                indegree[v.v]++;
            }
        }
        queue<int> q;
        for (int i = 0; i < V; i++) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }
        while (q.size() > 0) {
            int curr = q.front();
            q.pop();
            cout << curr << " ";
            for (Edge e : adj[curr]) {
                indegree[e.v]--;
                if (indegree[e.v] == 0) {
                    q.push(e.v);
                }
            }
        }
        cout << endl;
    }

    void bellmanford(int src) {
        vector<int> dist(V, INT_MAX);
        dist[src] = 0;

        // Step 1: Relax all edges V - 1 times
        for (int i = 0; i < V - 1; i++) {
            for (int u = 0; u < V; u++) {
                for (Edge e : adj[u]) {
                    if (dist[u] != INT_MAX && dist[e.v] > dist[u] + e.wt) {
                        dist[e.v] = dist[u] + e.wt;
                    }
                }
            }
        }

        // Step 2: Check for negative weight cycles
        for (int u = 0; u < V; u++) {
            for (Edge e : adj[u]) {
                if (dist[u] != INT_MAX && dist[e.v] > dist[u] + e.wt) {
                    cout << "Negative weight cycle detected!" << endl;
                    return;
                }
            }
        }

        // Step 3: Print shortest distances from src
        for (int i = 0; i < V; i++) {
            if (dist[i] == INT_MAX) {
                cout << "INF ";
            } else {
                cout << dist[i] << " ";
            }
        }
        cout << endl;
    }

    int minCost(int src, vector<bool>&isMst) {
        vector<int>dist(V, INT_MAX);
        int cost =0;
        priority_queue<pair<int,int> ,vector<pair<int,int>> , greater<pair<int,int>> >pq;
        pq.push({0, src});
        while(!pq.empty()) {
            int curr = pq.top().second;
            int wt = pq.top().first;
            pq.pop();
            if(!isMst[curr]) {
                isMst[curr] = true;
                cost += wt;
                for(Edge e: adj[curr]) {
                    pq.push({e.wt, e.v});
                }
            }

        }
        return cost;
    }
    

    int prism() {
        vector<bool>isMst(V, false);
        int src = 0;
        return minCost(src, isMst);
    }
};

int main() {
    Graph g(6);

    g.addEdge(0, 1, 2);
    g.addEdge(0, 2, 4);
    g.addEdge(1, 2, 1);
    g.addEdge(1, 3, 7);
    g.addEdge(2, 4, 3);
    g.addEdge(4, 3, 2);
    g.addEdge(4, 5, 5);
    g.addEdge(3, 5, 1);

    cout << "Topological Sort: ";
    g.toposort();

    cout << "Bellman-Ford from 0: ";
    g.bellmanford(0);
    cout << endl;
    cout << "mstcost : - " << g.prism() << endl;

    return 0;
}