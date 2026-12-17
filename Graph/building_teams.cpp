// #include <iostream>
// #include <vector>
// #include <algorithm>
// #include <climits>
// #include <queue>
// #include <list>
// using namespace std;

#include <bits/stdc++.h>

using namespace std;


void dfs_cycle_round_trip(int sr,int pars, vector<vector<int>> &adj, vector<bool>&vis, int &curr, vector<int>&par) {
    vis[sr] = true;
    for(int i : adj[sr]) {
        if(curr != -1 ) {
            return;
        }
        if(!vis[i]) {
            par[i] = sr;
            dfs_cycle_round_trip(i,sr, adj, vis,curr,par);
            if(curr !=  -1) {
                return ;
            }
        } else if(i != pars) {
            par[i] = sr;
            curr = i;
            
            return;
        }
    }
}
bool building_teams(int sr, int par, vector<vector<int>>& adj, vector<bool>&vis, vector<int>& dense) {
    vis[sr] = true;
    for(int i : adj[sr]) {
        if(!vis[i]) {
            dense[i] = dense[sr] +1;
            if(building_teams(i, sr, adj, vis, dense)) {
                return true;
            }
        } else if(i != par) {
            int len = abs(dense[sr] - dense[i]) +1;
            if(len %2 == 1) {
                return true;
            }
        }
    }
    return false;
}

int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>>conn;
    for(int i=0; i<m; i++) {
        int a;
        int b;
        cin >> a >> b;
        conn.push_back({a,b});
    }
    for(int i=0; i<conn.size(); i++) {
        conn[i][0] = conn[i][0]-1;
        conn[i][1] = conn[i][1] -1;
    }
    vector<vector<int>>graph(n+1);

    for(int i=0; i<m; i++) {
        graph[conn[i][0]].push_back(conn[i][1]);
        graph[conn[i][1]].push_back(conn[i][0]);
    }

    
        
    vector<bool>vis(n, false);
    vector<int>par(n, -1);
    int curr = -1;
    vector<vector<int>>adj(n);
    for(int i=0; i<n; i++) {
        for(int j=0; j<graph[i].size(); j++) {
            adj[i].push_back(graph[i][j]);
            adj[graph[i][j]].push_back(i);
        }
    }
    bool isTrue = true;
    
    vector<int>dense(n, -1);
    for(int i=0; i<n; i++) {
        if(!vis[i]) {
            if(building_teams(i, -1, adj, vis, dense)) {
                cout << "IMPOSSIBLE" << endl;
                isTrue = false;
                break;
            }
        }
    }
    if(isTrue) {
        for(int i=0; i<n; i++) {
            if(dense[i]%2  == 0) {
                cout << 2 << " ";
            } else {
                cout << 1 << " ";
            }
        }
        cout << endl;
    }
    
}
