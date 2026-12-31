#include<bits/stdc++.h>
using namespace std;
int main(){
    int n, res=0;
    cin>>n;
    int mul = 5;
    while(mul<=n){
        res+=n/mul;
        mul=mul*5;
    }
    cout<<res;
    return 0;
}