#include <iostream>
#include <vector>
using namespace std;


void helper(vector<int>&arr, int i, int n, int  &curr) {
    if(i >= n) {
        return ; 
    }
    if(arr[i] < arr[i-1]) {
        
        swap(arr[i-1], arr[i]);
        
        
    }
    helper(arr, i+1, n,  curr);
}
void bubble_sort(vector<int>&arr, int i) {
    if(i >= arr.size()) {
        return;
    }
    int a = arr[0];
    helper(arr, 1, arr.size()-i, a);
    // arr[arr.size()-i-1] = a;
    bubble_sort(arr,i+1);

}
int main() {
    vector<int>arr = {5,1,7,3,2};
    bubble_sort(arr, 0);
    for(int i=0; i<arr.size(); i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}