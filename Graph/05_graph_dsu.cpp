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
    Edge(int v, int wt) {
        this->v = v;
        this->wt = wt;
    }
};

class DSU {
public:
    int n;
    vector<int>par;
    vector<int> rank;
    DSU(int n) {
        this->n = n;
        for(int i=0; i<n; i++) {
            par.push_back(i);
        }  
        for(int i=0; i<n; i++) {
            rank.push_back(0);
        }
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


};

int main() {
    DSU dsu(5);
    dsu.Union(0, 1);
    dsu.Union(1, 2);
    dsu.getInfo();
    return 0;
}