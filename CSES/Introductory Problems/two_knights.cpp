#include<bits/stdc++.h>
using namespace std;
int main(){
    int n;
    cin>>n;
    vector<long long int> v(n);
    for(long long int k=1;k<=n;k++){
        v.at(k-1) = ((k*k)*(k+1)*(k+1))/2 - ((k)*(k+1)*(2*k+1))/2 - ((7*k)*(k+1))/2 + 16*k - 8;
    }
    for(auto it = v.begin();it<v.end();it++){
        cout<<*it<<"\n";
    }
    return 0;
}