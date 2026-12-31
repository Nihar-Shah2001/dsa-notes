#include<iostream>
#include<bits/stdc++.h>
using namespace std;
int main(){
    int n,val;
    cin>>n;
    vector<int> v(n);
    for(int i=0;i<n;i++){
        cin>>val;
        v.push_back(val);
    }
    long long int count=0;
    for(auto it=v.begin()+1;it<v.end();it++){
        if(*(it-1) >*it){
            count+=*(it-1)-*it;
            *it=*(it-1);
        }
    }
    cout<<count;
    return 0;
}