#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <list>
using namespace std;

class Graph {
    int V;
    list<int> *l;
public:
    Graph(int V) {
        this->V = V;
        l = new list<int>[V];
    }
    void addEdge(int p, int q) {
        l[p].push_back(q);
        l[q].push_back(p);
    }

    void display() {
        for(int i=0; i<V; i++) {
            cout  << i << " -> ";
            for(int e :l[i]) {
                cout << e << " ";
            }
            cout << endl;
        }
    }

    void bfs() {
        vector<bool>vis(V, false);
        queue<int>q;
        q.push(0);
        vis[0] = true;
        while(!q.empty()) {
            int curr = q.front();
            q.pop();
            cout << curr << " ";
            for(int i : l[curr]) {
                if(!vis[i]) {
                    q.push(i);
                    vis[i] = true;
                }
            }
        }
    }
    void dfs_helper(int src, vector<bool> &vis) {
        cout << src << " ";
        vis[src] = true;
        for(int i : l[src]) {
            if(!vis[i]) {
                dfs_helper(i, vis);
            }
        }
    }

    void dfs() {
        int src = 0;
        
        vector<bool>vis(V, false);
        for(int i=0; i<V; i++) {
            if(!vis[i]) {
                dfs_helper(i, vis);
            }
        }

    }

    bool cycle_detection_bfs() {
        queue<pair<int,int>>q;
        vector<bool>vis(V,false);
        q.push({0,-1});
        vis[0] = true;
        while(!q.empty()) {
            int curr = q.front().first;
            int par = q.front().second;
            for(int i : l[curr]) {
                if(!vis[i]) {
                    q.push({i, curr});
                    vis[i] = true;
                } else if(i != par) {
                    return true;
                }
            }
        }
        return false;

    }

    bool dfs_helper_cycle(int i, int par, vector<bool> &vis) {
        vis[i] = true;
        for(int e : l[i]) {
            if(!vis[i]) {
                dfs_helper_cycle(e, i, vis);
            } else if(i != par) {
                return true;
            }
        }
        return false;
    }

    bool cycle_detection_dfs() {
        vector<bool>vis(V,false);
        int src = 0;
        int par = -1;
        for(int i =0; i<V; i++) {
            if(!vis[i]) {
                if(dfs_helper_cycle(i, par, vis)) {
                    return true;
                }
            }
        }
        return false;
    }


};

int main() {
    Graph g(5);
    g.addEdge(1,2);
    g.addEdge(0,2);
    g.addEdge(3,1);
    g.addEdge(4,1);
    g.addEdge(2,4);
    g.addEdge(2,3);
    g.addEdge(0,3);
    g.display();
    g.bfs();
    cout << endl;
    g.dfs();
    if(g.cycle_detection_bfs()) {
        cout << "cycle form" << endl;
    }
    if(g.cycle_detection_dfs()) {
        cout << "cycle form " << endl;
    } 
}
