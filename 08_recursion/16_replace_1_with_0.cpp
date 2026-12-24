#include <iostream>
#include <vector>
using namespace std;

void helper(int &n, int &ans, int &power) {
    if(n <= 0) {
        return;
    }
    int rem = n%10;
    if(rem == 1) rem =0;
    ans = rem *power + ans;
    n = n/10;
    power *= 10;
    helper(n, ans, power);
}
int main() {

    int n = 151111;
    int ans =0;
    int power = 1;
    helper(n, ans,power);
    cout << ans << endl;

}