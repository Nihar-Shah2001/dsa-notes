#include<bits/stdc++.h>
using namespace std;
int main(){

    int n, val;
    cin >> n;
    vector<int> v;
    for(int i = 0; i < n; i++){
        cin >> val;
        v.push_back(val);
    }

    long long int curr_sum = v[0], max_sum = v[0];
    for(int i=1;i<n;i++){
        if(curr_sum + v[i] > v[i]){
            curr_sum = curr_sum + v[i];
        }
        else{
            curr_sum = v[i];
        }
        // curr_sum = max(curr_sum + v[i], v[i]);
        if (curr_sum > max_sum){
            max_sum = curr_sum;
        }
    }
    cout << max_sum;
    return 0;
}