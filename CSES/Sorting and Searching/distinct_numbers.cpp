#include<bits/stdc++.h>
using namespace std;

int main(){
    int n,val;
    cin>>n;
    vector<int> v;
    for(int i=0; i<n;i++){
        cin>>val;
        v.push_back(val);
    }

    int count=1;
    sort(v.begin(),v.end());
    for(int i=0;i<n-1;i++){
        if(v.at(i) != v.at(i+1)){
            count++;
        }
    }

    cout<<count;
    return 0;
}