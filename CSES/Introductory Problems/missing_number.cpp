#include<iostream>
#include<bits/stdc++.h>
using namespace std;
int main(){
    int n, val;
    cin>>n;
    vector<int> v(n,0);
    for(int i=0;i<n-1;i++){
        cin>>val;
        v.at(val-1)=1;
    }
    auto it = find(v.begin(), v.end(), 0);
    cout<< it - v.begin() + 1;
    return 0;
}