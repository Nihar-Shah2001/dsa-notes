#include<bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, val;
    long long int sum=0;
    cin >> n;
    vector<int> v;
    for(int i = 0; i < n; i++){
        cin >> val;
        v.push_back(val);
    }

    sort(v.begin(),v.end());
    int index = n / 2;
    for(int i = 0; i < n; i++){
        sum += abs(v[i] - v[index]);
    }
    cout << sum;
    return 0;
}