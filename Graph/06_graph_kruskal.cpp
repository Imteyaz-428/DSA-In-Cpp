#include <iostream>
#include <vector>
#include <list>
#include <vector>
#include <queue>
using namespace std;

class Edge {
public:
    int wt;
    int v;
    int u;
    Edge(int u, int v, int wt) {
        this->u = u;
        this->v = v;
        this->wt = wt;
    }
    // comparator -> <
    bool operator<(const Edge &other) const {
        return this->wt < other.wt;
    }
};

class DSU {
public:
    int n;
    vector<int>par;
    vector<int> rank;
    vector<Edge> adj;
    DSU(int n) {
        this->n = n;
        for(int i=0; i<n; i++) {
            par.push_back(i);
        }  
        for(int i=0; i<n; i++) {
            rank.push_back(0);
        }
        
    }
    void addEdge(int u, int v, int wt) {
        adj.push_back({u, v, wt});
    }

    int find(int x) {
        if(par[x] == x) {
            return x;
        }
        return par[x] = find(par[x]);
    }

    void Union(int a, int b) {
        int parA = find(a);
        int parB = find(b);
        if(parA == parB) {
            return ;
        }
        if(rank[parA] == rank[parB]) {
            par[parA] = parB;
            rank[parB]++;
        } else if(rank[parA] > rank[parB]) {
            par[parB] = parA;
        } else {
            par[parA] = parB;
        }

    }

    void getInfo() {
        cout << " par -> " ;
        for(int i=0; i<n; i++) {
            cout << i << " -> "  << par[i] << endl;
        }
        cout << " rank -> ";
        for(int i=0; i<n; i++) {
            cout << i << "-> " << rank[i] << endl;
        }
    }

    void kruskal() {
        sort(adj.begin(), adj.end());
        int cost =0;
        for(int i=0; i<adj.size(); i++) {
            
            Edge e = adj[i];
            int parU = find(e.u);
            int parV = find(e.v);
            if(parU != parV) {
                Union(e.u, e.v);
                cost += e.wt;
            }

        }
        cout << "cost -> " << cost << endl;
    }


};

int main() {
    DSU graph(4);
    graph.addEdge(0,1,10);
    graph.addEdge(0,2,6);
    graph.addEdge(0,3,5);
    graph.addEdge(1,3,15);
    graph.addEdge(2,3,4);
    graph.kruskal();
}