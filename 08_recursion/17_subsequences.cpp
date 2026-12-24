#include <iostream>
#include <vector>
using namespace std;

bool palindrom(string curr) {
    for(int i=1; i<curr.size(); i++) {
        if(curr[i] == '0' && curr[i-1] == '0') {
            return true;
        }
    }
    return false;
}
void helper(string curr, string ans, int &count, int i) {
    if(i >= curr.size()) {
        if(palindrom(ans)) {
            count++;
        }
        return;
    }

    if(i < curr.size()) {
        helper(curr, ans + curr[i], count, i+1 );
    }
    helper(curr, ans, count, i+1);
}
int main() {
    string curr = "011101";
    int count =0;
    string ans = "";
    helper(curr, ans, count, 0);
    cout << count << endl;
}