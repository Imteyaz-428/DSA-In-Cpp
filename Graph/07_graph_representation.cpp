#include <iostream>
#include <vector>
#include <list>
using namespace std;


int main() {
    int n ;
    cin >> n;
    vector<vector<int>> l(n, vector<int>(2,0));
    for(int i=0; i<n; i++) {
        cin >> l[i][0];
        cin >> l[i][1];
    }

    vector<vector<int>>mat(n, vector<int>(n,0));
    for(int i=0; i<n; i++) {
        int a = l[i][0];
        int b = l[i][1];
        mat[a][b] = 1;
        mat[b][a] = 1;
    }
    for(int i=0; i<n; i++) {
        for(int j=0; j<n; j++) {
            cout << mat[i][j] << " ";
        }
        cout << endl;
    }
    
}