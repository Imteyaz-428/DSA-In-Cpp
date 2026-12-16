#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <list>
using namespace std;

// #include <bits/stdc++.h>

// using namespace std;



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
    
    
    int size =  -1;
    queue<pair<int,int>>q;
    vector<int>par(n, -1);
    q.push({0,0});
    vector<bool>vis(n, false);
    vis[0] = true;
    par[0] = 0;
    
    while(!q.empty()) {
        int curr = q.front().first;
        int count = q.front().second;
        if(curr == n-1) {
            
            size = count;
        }
        q.pop();
        for(int j : adj[curr]) {
            if(!vis[j]) {
                q.push({j, count+1});
                par[j] = curr;
                vis[j] = true;

            }
        }
    }
    
    
    if(size == -1) {
        cout << "IMPOSSIBLE";
    } else {
        vector<int>ans;
        int i =n-1;
        while(i != -1 && par[i] != i) {
            ans.push_back(i);
            i = par[i];
        }
        ans.push_back(0);
        reverse(ans.begin(), ans.end());
        cout << ans.size() << endl;
        for(int i=0; i<ans.size(); i++) {
            cout << ans[i]+1 << " ";
        }
        cout << endl;
    }
    



}