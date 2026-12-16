#include <iostream>
#include <vector>
#include <list>
#include <queue>
#include <algorithm>
using namespace std;
// #include <bits/stdc++.h>

// using namespace std;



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
    vector<vector<int>>adj(n+1);

    for(int i=0; i<m; i++) {
        adj[conn[i][0]].push_back(conn[i][1]);
        adj[conn[i][1]].push_back(conn[i][0]);
    }

    vector<bool>vis(n, false);
    int curr = -1;
    vector<int>par(n, -1);
    for(int i=0; i<n; i++) {
        if(!vis[i] && curr == -1) {
            dfs_cycle_round_trip(i, -1, adj, vis, curr,par);
        }
    }
    if(curr == -1) {
        cout << "IMPOSSIBLE" << endl;
        
    } else {
        vector<int> ans;
        int a = curr;
        ans.push_back(curr+1);
        int i = par[curr];
        while(i != curr  ) {
            ans.push_back(i+1);
            i = par[i];

        }
        ans.push_back(a+1);
        reverse(ans.begin(), ans.end());
        cout << ans.size() << endl;
        for(int i : ans) {
            cout << i<< " " ;
        }
        cout << endl;
    }

    








    // vector<int>par(n, -1);
    // queue<pair<int,int>>q;
    // int idx = -1;
    // q.push({0,-1});
    // while(!q.empty()) {
    //     int curr = q.front().first;
    //     int pars = q.front().second;
    //     for(int j : adj[curr]) {
    //         if(!vis[j]) {
    //             q.push({j,curr});
    //             par[j] = curr;
    //             vis[j] = true;
    //         } else if(pars != j) {
    //             par[j] = curr;
    //             idx = j;
    //             break;
                
    //         }
    //     }
    // }

    // if(idx == -1) {
    //     cout << "IMPOSSIBLE";
    // } else {
    //     vector<int>ans;
    //     int i =idx;
    //     while(i != -1 && par[i] != i) {
    //         ans.push_back(i);
    //         i = par[i];
    //     }
        
    //     reverse(ans.begin(), ans.end());
    //     cout << ans.size() << endl;
    //     for(int i=0; i<ans.size(); i++) {
    //         cout << ans[i]+1 << " ";
    //     }
    //     cout << endl;
    // }
}