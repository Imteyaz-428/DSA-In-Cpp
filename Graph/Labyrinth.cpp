#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <list>
#include <algorithm>
using namespace std;

// #include <bits/stdc++.h>

// using namespace std;



int main() {
    int n, m;
    cin >>n >> m;
    vector<vector<char>> maps(n,vector<char>(m));
    for(int i=0; i<n; i++) {
        for(int j=0; j<m; j++) {
            cin >> maps[i][j];
        }
    }
    int count =0;
    vector<vector<bool>> vis(n, vector<bool>(m, false));
    
    queue<pair<int,int>> q;
    for(int i=0; i<n; i++) {
        for(int j=0; j<m; j++) {
            if(maps[i][j] == 'A') {
                q.push({i,j});
                vis[i][j] = true;
                
            }
        }
    }
    string ans = "";
    int a = -1;
    int b = -1;

    
    
    

    while(!q.empty()) {
        auto d = q.front();
        q.pop();
        int i = d.first;
        int j = d.second;
        if(maps[i][j] == 'B') {
            a = i;
            b = j;
            break;
        }
        if(i-1 >= 0 && (maps[i-1][j] == 'B' || maps[i-1][j] == '.') && !vis[i-1][j]) {
            q.push({i-1,j});
            if(maps[i-1][j] !='B') {
                maps[i-1][j] = 'D';
            } else {
                ans += 'D';
                a = i;
                b = j;
                break;
            }
            vis[i-1][j] = true;
        }
        if(i+1 < n && (maps[i+1][j] == 'B'  || maps[i+1][j] == '.' )&& !vis[i+1][j]) {
            q.push({i+1, j});
            if(maps[i+1][j] != 'B') {
                maps[i+1][j] = 'U';
            } else {
                ans += 'U';
                a = i;
                b = j;
                break;
            }
            vis[i+1][j] = true;
        }
        if(j -1 >= 0 && (maps[i][j-1] == 'B' || maps[i][j-1]  == '.' )&& !vis[i][j-1]) {
            q.push({i, j-1});
            if(maps[i][j-1] != 'B') {
                maps[i][j-1] = 'R';
            } else {
                ans += 'R';
                a =i;
                b =j;
                break;
            }
            vis[i][j-1] = true;
        }
        if(j+1 < m && (maps[i][j+1]  == 'B' ||  maps[i][j+1] == '.' ) && !vis[i][j+1]) {
            q.push({i, j+1});
            if(maps[i][j+1]  != 'B') {
                maps[i][j+1] = 'L';
            } else {
                ans += 'L';
                a =i;
                b =j;
                break;
            }
            vis[i][j+1] = true;
        }
    }
    
    int i=a;
    int j = b;
    
   
   
    if(a == -1 || b == -1) {
        cout << "NO" << endl;
    } else {
        char k = ans[0];
        ans.pop_back();
         while(maps[i][j] != 'A') {
            if(maps[i][j] == 'U') {
                i = i-1;
                ans += 'U';
                continue;
            }
            if(maps[i][j] == 'D') {
                i = i+1;
                ans += 'D';
                continue;
            }
            if(maps[i][j] == 'R') {
                j = j+1;
                ans += 'R';
                continue;
            }
            if(maps[i][j] == 'L') {
                j =j -1;
                ans += 'L';
                continue;
            }
        }

        reverse(ans.begin(), ans.end());
        ans += k;
        string ans1 = "";
        for(char ch : ans) {
            if(ch == 'L') {
                ans1 += 'R';
            } else if(ch == 'R') {
                ans1 += 'L';
            } else if(ch == 'U') {
                ans1 += 'D';
            } else {
                ans1 += 'U';
            }
            
        }
        cout << "YES" << endl;
        cout <<  ans1.length() << endl;
        cout << ans1 << endl;
    }
    

    




    // for(int i=0; i<n; i++) {
    //     for(int j=0; j<m; j++) {
    //         if(maps[i][j] == 'A' && !vis[i][j]) {
    //             dfss(maps, i, j, vis, count,"");
    //             count++;
    //         }
    //     }
    // }
    // if(ans.size() > 0) {
    //     int a = INT_MAX;
    //     string curr ;
    //     for(int i=0; i<ans.size(); i++ ) {
    //         if(ans[i].size() < a) {
    //             curr = ans[i];
    //             a = ans[i].size();
    //         }
    //     }
    //     cout << "YES" << endl;
    //     cout << curr.length() << endl;
    //     cout << curr << endl;
    // } else {
    //     cout << "NO" << endl;
    // }
    
    

    
}
// vector<string> ans;
// void dfss(vector<vector<char>> &arr, int i, int j, vector<vector<bool>>&vis, int &count,string curr) {
//     if(i < 0 || j < 0 || i >= arr.size() || j >= arr[0].size() || arr[i][j] == '#' || vis[i][j]) {
//         return ;
//     }
//     if(arr[i][j] == 'B') {
//         ans.push_back(curr);
//         return;
//     }
    
//     vis[i][j]= true;
//     count = count+1;
//     dfss(arr, i-1, j,vis,count, curr + 'U');
//     dfss(arr, i, j-1,vis,count, curr+'L');
//     dfss(arr , i+1, j,vis,count, curr + 'D');
//     dfss(arr, i, j+1,vis,count,curr + 'R');
//     vis[i][j] = false;

// }