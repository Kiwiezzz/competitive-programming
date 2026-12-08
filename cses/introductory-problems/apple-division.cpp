// Problem: https://cses.fi/problemset/task/1623
// Approach: Bitmask enumeration over all 2^n subsets to minimize group weight difference
// Complexity: Time O(n * 2^n) | Space O(n)

#include <iostream>
#include <vector>
#include <numeric>
#include <cmath>
#include <limits>
 
using namespace std;
int main(){
    int n;
    cin >> n;
 
    vector<long long> manzanas(n);
 
    for (int i = 0; i<n ; i++){
        int peso;
        cin >> peso;
        manzanas[i] = peso;
    }
 
    long long max_combination = 1 << n, min = std::numeric_limits<long long>::max();
 
    for(int i = 0; i < max_combination; i++){
        long long sum_a= 0;
        long long sum_b = 0;
 
        int j = i;
        for (int k = 0; k < n; k++){
 
            if(j%2 == 0){
                sum_a += manzanas[k];
            }
            else{
                sum_b += manzanas[k];
            }
            j = j>>1;
        }
 
        long long diff = abs(sum_a - sum_b);
        if(diff < min){
            min = diff;
        }    
    }
 
    cout << min << endl;
 
 
    return 0;
}