#include<bits/stdc++.h>
using namespace std;
int main(){
    int t, a, b, x, y;
    cin>>t;
    for(int i=0;i<t;i++){
        cin>>a;
        cin>>b;
        x = (2*a-b);
        y = (2*b -a);
        if((x%3==0) & (y%3==0) & (x>=0) & (y>=0)){
            cout<<"YES"<<"\n";
        }
        else{
            cout<<"NO"<<"\n";
        }
    }
    return 0;
}