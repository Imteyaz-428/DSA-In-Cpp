#include <iostream>
#include <vector>
#include <list>
#include <queue>
#include <climits>

using namespace std;


class Edge {
public:
    int wt;
    
    int v;
    Edge( int v, int wt) {
        
        this->wt = wt;
        this->v = v;
    }

};


void dijkastras( int src, vector<vector<Edge>> &g, int V) {
   
    priority_queue<pair<int,int> , vector<pair<int,int>>,greater<pair<int,int>> >pq;
    vector<int> dist(V, INT_MAX);
    dist[src] = 0;
    pq.push({src,0});
    
    while(!pq.empty()) {
        int wt = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        for(Edge e: g[u]) {
            if(dist[e.v]> dist[u] + e.wt) {
                dist[e.v] = dist[u] + e.wt;
                pq.push({dist[e.v], e.v});
                
            }
        }
    }
    for (int i = 0; i < V; i++) {
        if (dist[i] == INT_MAX) {
            cout << "INF ";
        } else {
            cout << dist[i] << " ";
        }
    }
    cout << endl;

}


int main() {
    int V= 5;
    vector<vector<Edge>> g(V);
    g[0].push_back(Edge(1, 1));
    g[1].push_back(Edge(2,3));
    g[2].push_back(Edge(1,4));
    g[3].push_back(Edge(4,8));
    dijkastras(0, g, V);


}